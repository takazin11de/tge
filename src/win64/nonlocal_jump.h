// TGE Win64 jmp_buf: GPRs [0,64), RSP 64, resume PC 72, XMM6..15
// [80,240), shadow stack position 240, reserved 248. No CRT or SEH.
// RAX points to the environment. No instruction changes MXCSR or x87 state.
static void jumpRegisters(int restore){
 static int regs[]={3,5,6,7,12,13,14,15};
 for(int i=0;i<8;i++){
  int r=regs[i];
  byte(r<8?0x48:0x4c);pair(restore?0x8b:0x89,0x40+8*(r&7));byte(i*8);
 }
 for(int i=6;i<=15;i++){
  byte(0xf3);if(i>=8)byte(0x44);
  pair(0x0f,restore?0x6f:0x7f);byte(0x80+8*(i&7));word(80+16*(i-6)); // movdqu
 }
}
static void saveContext(void){
 jumpRegisters(0);
 pair(0x48,0x89);pair(0x60,64); // mov [rax+64],rsp
 pair(0x31,0xc9); // xor ecx,ecx; RDSSPQ acts as a NOP without SHSTK
 pair(0xf3,0x48);pair(0x0f,0x1e);byte(0xc9);
 pair(0x48,0x89);byte(0x88);word(240);
 pair(0x48,0x8d);byte(0x0d);int delta=pos;word(0); // lea rcx,[rip+resume]
 pair(0x48,0x89);pair(0x48,72);
 pair(0x31,0xc0); // initial result
 put(image+delta,pos-delta-4); // both paths reach the same INT spill
}
static void restoreContext(void){
 // Discard shadow return slots for skipped calls if hardware SHSTK is active.
 pair(0x31,0xc9);
 pair(0xf3,0x48);pair(0x0f,0x1e);byte(0xc9); // rdsspq rcx
 pair(0x48,0x85);byte(0xc9);
 byte(0x74);int skip=pos;byte(0);
 pair(0x48,0x8b);byte(0x90);word(240); // mov rdx,[rax+240]
 pair(0x48,0x29);byte(0xca); // sub rdx,rcx
 pair(0x73,2);pair(0x0f,0x0b); // reject a shadow stack moving in the wrong direction
 pair(0x48,0xc1);pair(0xea,3); // shr rdx,3
 int loop=pos;
 pair(0x48,0x85);byte(0xd2);
 byte(0x74);int done=pos;byte(0);
 byte(0xb9);word(255);
 pair(0x48,0x39);byte(0xca); // cmp rdx,rcx
 pair(0x48,0x0f);pair(0x42,0xca); // cmovb rcx,rdx
 pair(0xf3,0x48);pair(0x0f,0xae);byte(0xe9); // incsspq rcx
 pair(0x48,0x29);byte(0xca);
 pair(0xeb,loop-pos-2);
 image[skip]=pos-skip-1;image[done]=pos-done-1;
 jumpRegisters(1);
 pair(0x4c,0x8b);pair(0x58,72); // mov r11,[rax+72]
 pair(0x48,0x8b);pair(0x60,64); // mov rsp,[rax+64]
 byte(0x44);pair(0x89,0xd0); // mov eax,r10d
 pair(0x85,0xc0);pair(0x75,2);pair(0xff,0xc0); // zero becomes one
 byte(0x41);pair(0xff,0xe3); // jmp r11
}
