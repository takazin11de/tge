"""Check TGE against a local Windows SDK 10.0.26100.x. No downloads or DLL execution."""
from pathlib import Path
import argparse,csv,os,re,shutil,struct,subprocess,tempfile
root=Path(__file__).resolve().parents[2]
def read_headers():
    return {f.stem:f.read_text(encoding='utf-8') for f in sorted((root/'include').glob('*.h'))
            if f.stem=='_wcc_win' or '<_wcc_win.h>' in f.read_text(encoding='utf-8')}
headers=read_headers()
text='\n'.join(headers.values())
records=sorted(set(re.findall(r'typedef\s+(?:struct|union)\s*\w*\s*\{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*\}\s*(\w+)',text)))
macros=set(re.findall(r'^#define\s+(\w+)',text,re.M))
nums=sorted(set(re.findall(r'^#define +(\w+) +(?:0[xX][0-9a-fA-F]+|\d+|\(-\d+\))[UuLl]*[ \t]*$',text,re.M)))
# Enumerators are C expressions, not necessarily preprocessor macros.
# Keep these checks even if a TGE declaration is accidentally removed.
enum_names=set("""
FindExInfoStandard FindExInfoBasic FindExSearchNameMatch FindExSearchLimitToDirectories
FindStreamInfoStandard FileBasicInfo FileStandardInfo FileNameInfo FileRenameInfo
FileDispositionInfo FileEndOfFileInfo FileStreamInfo FileAlignmentInfo FileIdInfo
FileCaseSensitiveInfo FileNormalizedNameInfo LowMemoryResourceNotification HighMemoryResourceNotification
ComputerNameNetBIOS ComputerNameDnsHostname ComputerNamePhysicalDnsFullyQualified
VmOfferPriorityVeryLow VmOfferPriorityLow VmOfferPriorityBelowNormal VmOfferPriorityNormal
CLSCTX_INPROC_HANDLER CLSCTX_INPROC_SERVER CLSCTX_LOCAL_SERVER CLSCTX_REMOTE_SERVER
COINIT_APARTMENTTHREADED COINIT_DISABLE_OLE1DDE COINIT_MULTITHREADED COINIT_SPEED_OVER_MEMORY
DWMWA_BORDER_COLOR DWMWA_CAPTION_COLOR DWMWA_CLOAKED DWMWA_EXTENDED_FRAME_BOUNDS
DWMWA_SYSTEMBACKDROP_TYPE DWMWA_TEXT_COLOR DWMWA_USE_IMMERSIVE_DARK_MODE DWMWA_WINDOW_CORNER_PREFERENCE
DWMWCP_DEFAULT DWMWCP_DONOTROUND DWMWCP_ROUND DWMWCP_ROUNDSMALL IPPROTO_TCP IPPROTO_UDP
""".split())
nums=sorted(set(nums)|enum_names)
functions={n for f in (root/'tools/exports').glob('*.txt') if f.stem!='ucrtbase' for n in f.read_text().split()}
fields='BITMAPFILEHEADER.bfOffBits BITMAPV5HEADER.bV5ProfileData DIBSECTION.dshSection PIXELFORMATDESCRIPTOR.dwLayerMask EXTLOGPEN.elpHatch DEVMODEA.dmFields DEVMODEW.dmPosition DEVMODEA.dmPelsWidth DEVMODEW.dmPelsWidth DISPLAY_DEVICEW.StateFlags ENUMLOGFONTEXW.elfScript MONITORINFOEXA.szDevice MONITORINFOEXW.szDevice NONCLIENTMETRICSA.lfMenuFont NONCLIENTMETRICSW.iPaddedBorderWidth ICONINFOEXW.szModName FLASHWINFO.hwnd NCCALCSIZE_PARAMS.lppos DRAWTEXTPARAMS.uiLengthDrawn MSGBOXPARAMSW.lpfnMsgBoxCallback INPUT.mi RAWINPUT.data RAWMOUSE.usButtonData TOUCHINPUT.dwExtraInfo UPDATELAYEREDWINDOWINFO.prcDirty STARTUPINFOEXA.lpAttributeList STARTUPINFOEXW.lpAttributeList FILE_BASIC_INFO.FileAttributes FILE_STANDARD_INFO.NumberOfLinks FILE_STANDARD_INFO.Directory FILE_ID_INFO.FileId FILE_STREAM_INFO.StreamName FILE_NOTIFY_INFORMATION.FileName WIN32_FIND_STREAM_DATA.cStreamName OVERLAPPED_ENTRY.lpOverlapped OVERLAPPED_ENTRY.dwNumberOfBytesTransferred WIN32_MEMORY_RANGE_ENTRY.NumberOfBytes CREATEFILE2_EXTENDED_PARAMETERS.hTemplateFile HEAP_SUMMARY.cbAllocated PROCESSOR_NUMBER.Number IO_COUNTERS.ReadTransferCount WNDCLASSEXW.hIconSm WNDCLASSW.lpfnWndProc STARTUPINFOW.hStdInput SYSTEM_INFO.dwActiveProcessorMask OVERLAPPED.hEvent OVERLAPPED.Pointer MEMORY_BASIC_INFORMATION.RegionSize MENUITEMINFOW.hbmpItem OPENFILENAMEW.lpstrFile MSG.pt BITMAP.bmBits LOGFONTW.lfFaceName WIN32_FIND_DATAW.cFileName WSADATA.lpVendorInfo PAINTSTRUCT.rgbReserved FILETIME.dwHighDateTime IMAGE_DOS_HEADER.e_lfanew SYSTEMTIME.wMilliseconds PROCESS_INFORMATION.dwProcessId CONSOLE_SCREEN_BUFFER_INFO.srWindow'.split()
expressions=[tuple(line.rsplit(' ',1)) for line in (root/'tools/sdk/sdk_values.txt').read_text().splitlines()]
for t in 'LVITEMA LVITEMW TVITEMW TCITEMW DCB COMMTIMEOUTS VARIANT SAFEARRAY DECIMAL CERT_CONTEXT CERT_INFO IMAGE_OPTIONAL_HEADER64 IMAGE_NT_HEADERS64 DXGI_ADAPTER_DESC DXGI_SWAP_CHAIN_DESC D3D11_TEXTURE2D_DESC WICRect'.split():
    for key,value in [('sizeof '+t,'sizeof('+t+')'),('alignof '+t,'_Alignof('+t+')')]:
        if (key,value) not in expressions:expressions.append((key,value))
for field in 'LVITEMW.lParam TVITEMW.lParam TCITEMW.pszText SAFEARRAY.pvData CERT_CONTEXT.pCertInfo DCB.BaudRate IDXGIFactoryVtbl.CreateSwapChain ID3D11DeviceVtbl.CreateTexture2D IWICImagingFactoryVtbl.CreateBitmap'.split():
    expressions.append((field,'offsetof('+field.replace('.',',')+')'))
prefix='''#define WINVER 0x0A00
#define _WIN32_WINNT 0x0A00
#define UNICODE 1
#define _UNICODE 1
#include <stddef.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <iphlpapi.h>
#include <winhttp.h>
#include <winsvc.h>
#include <setupapi.h>
#include <commdlg.h>
#include <shellapi.h>
#include <ole2.h>
#include <mmsystem.h>
#include <dwmapi.h>
#include <winver.h>
#include <wincrypt.h>
#include <oleauto.h>
#include <dxgi.h>
#include <d3d11.h>
#include <wincodec.h>
'''
marker=0x2131304343575aa5
missing=0xfeeffeef11223344
def program():
    s=prefix+'\nunsigned long long results[]={'+hex(marker)+'ULL,\n'
    for k,v in expressions:
        line='(unsigned long long)('+v+'),\n'
        if k in nums and k not in enum_names:line='#ifdef '+k+'\n'+line+'#else\n'+hex(missing)+'ULL,\n#endif\n'
        s+=line
    return s+'0x56781234ULL};\nint main(void){return results[0]==0;}\n'
def values(path):
    b=path.read_bytes();mark=struct.pack('<Q',marker)
    for m in re.finditer(re.escape(mark),b):
        at=m.end()
        if at+8*(len(expressions)+1)>len(b):continue
        data=struct.unpack_from('<'+'Q'*(len(expressions)+1),b,at)
        if data[-1]==0x56781234:return data[:-1]
    raise ValueError('No complete comparison array in '+str(path))
def write(out,name,head,rows):
    with (out/name).open('w',encoding='utf-8-sig',newline='') as f:
        w=csv.writer(f);w.writerow(head);w.writerows(rows)
def catalog(out):
    hits=set(records)|macros|functions
    hits.update(re.findall(r"^\s*(\w+)\s*=\s*\d+",text,re.M))
    hits.update(re.findall(r'\(\*(\w+)\)\(',text))
    hits.update(re.findall(r'typedef enum[^;]*\}\s*(\w+)',text))
    with (root/'tools/sdk/public_symbols.csv').open(encoding='utf8') as f:
        entries=sorted(set(tuple(row) for row in list(csv.reader(f))[1:] if len(row)==3))
    rows=[(h+'.h',c,n,'name_present' if n in hits else 'review','https://learn.microsoft.com/en-us/windows/win32/api/'+h+'/') for h,c,n in entries]
    write(out,'public-names.csv',['header','category','identifier','status','reference'],rows)
    print(len(entries),'Microsoft Learn index rows;',sum(r[3]=='review' for r in rows),'need review')
    print(len(functions),'DLL names,',len(records),'records,',len(macros),'macro names')
def find_sdk(path):
    p=Path(path) if path else Path(os.environ.get('ProgramFiles(x86)','C:/Program Files (x86)'))/'Windows Kits/10/Include'
    if not re.fullmatch(r'10\.0\.26100\.\d+',p.name):
        versions=[d for d in p.glob('10.0.26100.*') if d.is_dir() and d.name.split('.')[-1].isdigit()]
        if not versions:raise SystemExit('Missing SDK 10.0.26100.x. Use --sdk with the Include/version directory.')
        p=max(versions,key=lambda d:int(d.name.split('.')[-1]))
    if not all((p/x).is_dir() for x in ('shared','um','ucrt')):raise SystemExit('SDK requires shared, um and ucrt directories')
    return p.resolve()
def inventory(sdk,out):
    def rows():
        for folder in ['um','shared','winrt']:
            for path in sorted((sdk/folder).rglob('*')):
                if path.suffix.lower() not in ('.h','.hpp'):continue
                data=path.read_bytes()
                s=data.decode('utf-16' if data.startswith((b'\xff\xfe',b'\xfe\xff')) else 'utf-8-sig',errors='replace')
                s=re.sub(r'/\*.*?\*/|//[^\n]*',' ',s,flags=re.S)
                for name in sorted(set(re.findall(r'^[ \t]*#[ \t]*define[ \t]+([a-zA-Z_]\w*)',s,re.M))):
                    yield sdk.name,str(path.relative_to(sdk)),name,int(name in macros)
    write(out,'sdk-macros.csv',['sdk','file','raw_identifier','wcc_name_present'],rows())
def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sdk');parser.add_argument('--cc',default=str(root/'tge.exe'))
    parser.add_argument('--out',type=Path,default=root/'build/sdk26100')
    parser.add_argument('--tge-only',action='store_true')
    parser.add_argument('--inventory-only',action='store_true')
    a=parser.parse_args();out=a.out.resolve();out.mkdir(exist_ok=True,parents=True)
    catalog(out)
    sdk=None
    if a.tge_only and a.inventory_only:parser.error('Select one mode')
    if not a.tge_only:
        sdk=find_sdk(a.sdk);print('SDK',sdk)
        inventory(sdk,out)
        from sdk_scope import scope
        scope(out,macros)
        if a.inventory_only:return
    with tempfile.TemporaryDirectory() as tmp:
        d=Path(tmp);src=d/'probe.c';src.write_text(program(),encoding='ascii')
        exe=d/'wccprobe.exe'
        subprocess.run([str(Path(a.cc).resolve()),'cc',str(src),'-o',str(exe)],check=True)
        actual=values(exe)
        if missing in actual:raise ValueError('TGE probe missing macro '+expressions[actual.index(missing)][0])
        write(out,'wcc-values.csv',['expression','win64_bits'],[(k,hex(v)) for (k,_),v in zip(expressions,actual)])
        print(len(actual),'TGE values extracted')
        if not sdk:return
        if not shutil.which('cl'):raise SystemExit('Run in a Visual Studio x64 Native Tools Command Prompt with cl.exe.')
        obj=d/'sdk.obj'
        flags=['/I'+str(sdk/x) for x in ['ucrt','shared','um','winrt']]
        code=src.read_text()
        src.write_text('#ifndef _M_X64\n#error x64 compiler required\n#endif\n'+code,encoding='ascii')
        subprocess.run(['cl','/nologo','/TC','/std:c17','/c','/Fo'+str(obj),*flags,str(src)],cwd=d,check=True)
        ref=values(obj)
        rows=[(sdk.name,k,hex(x),'missing' if y==missing else hex(y),'match' if x==y else 'review') for (k,_),x,y in zip(expressions,actual,ref)]
        write(out,'comparison.csv',['sdk','expression','wcc','sdk_bits','result'],rows)
        diffs=sum(r[-1]!='match' for r in rows)
        print(diffs,'differences in',len(rows),'checks')
        if diffs:raise SystemExit(1)
if __name__=='__main__':main()
