// PE32+ static TLS. Initializers use ordinary linker addresses until the
// data fixups are resolved, then only TLS objects enter the template.
typedef struct TlsSlot{int at,size,offset;struct TlsSlot*next;}TlsSlot;
static TlsSlot*tlsSlots;
static int tlsTemplate;
static int tlsIndex=-1,tlsDir,tlsEnd;
static Rel*tlsRefs;static int nTlsRefs,tlsCap;
static void tlsReserve(void){
 if(tlsIndex<0){tlsIndex=reserve(4);tlsDir=reserve(48);}
}
static TlsSlot*tlsFind(int at){
 for(TlsSlot*s=tlsSlots;s;s=s->next)if(s->at==at)return s;
 return 0;
}
static void tlsRegister(int at,int size){
 if(at<0||!size)return;
 if(tlsFind(at))return;
 tlsEnd=align(tlsEnd,16);
 if(size>DATA_LIMIT-tlsEnd)fail("TLS template too large");
 TlsSlot*s=mem(sizeof *s);*s=(TlsSlot){at,size,tlsEnd,tlsSlots};tlsSlots=s;
 tlsEnd+=size;
}
static void tlsReference(int at){
 tlsRefs=growTable(tlsRefs,nTlsRefs,&tlsCap,sizeof *tlsRefs);
 tlsRefs[nTlsRefs++]=(Rel){pos,at};word(0);
}
static int dataOffset(int);
static void tlsDirectory(B*o,int rva){
 if(!tlsEnd&&!nTlsRefs)return;
 used=align(used,16);
 int start=reserve(tlsEnd);tlsTemplate=start;
 for(TlsSlot*s=tlsSlots;s;s=s->next)memcpy(data+start+s->offset,data+s->at,s->size);
 for(int i=0;i<nTlsRefs;i++){
  TlsSlot*s=tlsFind(dataOffset(tlsRefs[i].offset));
  if(!s)fail("missing TLS definition");
  put(image+tlsRefs[i].at,s->offset);
 }
 W base=0x140000000ULL+rva;
 W values[]={base+start,base+start+tlsEnd,base+tlsIndex,base+tlsDir+40};
 for(int i=0;i<4;i++){
  put(data+tlsDir+8*i,values[i]);put(data+tlsDir+8*i+4,values[i]>>32);
 }
 put(data+tlsDir+36,5<<20);
 put(o+184,rva+tlsDir);put(o+188,40);
}
