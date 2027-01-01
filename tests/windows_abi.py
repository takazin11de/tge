"""Check the same Win64 ABI facts against TGE and a MinGW-w64 compiler."""
import argparse, os, struct, subprocess, tempfile
from pathlib import Path
root=Path(__file__).resolve().parents[1]
tests=root/'tests'
fields="""
POINT x y
RECT left top right bottom
GUID Data1 Data2 Data3 Data4
FILETIME dwLowDateTime dwHighDateTime
SECURITY_ATTRIBUTES nLength lpSecurityDescriptor bInheritHandle
OVERLAPPED Internal InternalHigh Offset OffsetHigh hEvent
SYSTEM_INFO dwPageSize lpMinimumApplicationAddress dwActiveProcessorMask dwNumberOfProcessors
STARTUPINFOW cb lpDesktop dwFlags hStdInput hStdError
PROCESS_INFORMATION hProcess hThread dwProcessId dwThreadId
WIN32_FIND_DATAW dwFileAttributes nFileSizeHigh cFileName cAlternateFileName
MSG hwnd message wParam lParam time pt
WNDCLASSEXW cbSize lpfnWndProc hInstance lpszClassName hIconSm
PAINTSTRUCT hdc rcPaint rgbReserved
BITMAPINFOHEADER biSize biWidth biBitCount biCompression biClrImportant
NMHDR hwndFrom idFrom code
INITCOMMONCONTROLSEX dwSize dwICC
WSADATA wVersion iMaxSockets lpVendorInfo szDescription szSystemStatus
SOCKADDR_IN sin_family sin_port sin_addr sin_zero
SOCKADDR_IN6 sin6_family sin6_port sin6_flowinfo sin6_addr sin6_scope_id
SOCKET_ADDRESS lpSockaddr iSockaddrLength
URL_COMPONENTS dwStructSize lpszScheme dwSchemeLength nScheme lpszHostName dwHostNameLength nPort lpszUserName dwUserNameLength lpszPassword dwPasswordLength lpszUrlPath dwUrlPathLength lpszExtraInfo dwExtraInfoLength
WINHTTP_PROXY_INFO dwAccessType lpszProxy lpszProxyBypass
WINHTTP_CURRENT_USER_IE_PROXY_CONFIG fAutoDetect lpszAutoConfigUrl lpszProxy lpszProxyBypass
SERVICE_STATUS dwServiceType dwCurrentState dwControlsAccepted dwWin32ExitCode dwServiceSpecificExitCode dwCheckPoint dwWaitHint
SERVICE_STATUS_PROCESS dwCurrentState dwProcessId dwServiceFlags
ENUM_SERVICE_STATUSA lpServiceName lpDisplayName ServiceStatus
ENUM_SERVICE_STATUS_PROCESSW lpServiceName lpDisplayName ServiceStatusProcess
SERVICE_TABLE_ENTRYW lpServiceName lpServiceProc
QUERY_SERVICE_CONFIGW dwServiceType dwStartType dwErrorControl lpBinaryPathName lpLoadOrderGroup dwTagId lpDependencies lpServiceStartName lpDisplayName
SP_DEVINFO_DATA cbSize ClassGuid DevInst Reserved
SP_DEVICE_INTERFACE_DATA cbSize InterfaceClassGuid Flags Reserved
SP_DEVICE_INTERFACE_DETAIL_DATA_A cbSize DevicePath
SP_DEVICE_INTERFACE_DETAIL_DATA_W cbSize DevicePath
TASKDIALOG_BUTTON nButtonID pszButtonText
TASKDIALOGCONFIG cbSize hwndParent hInstance dwFlags dwCommonButtons pszWindowTitle hMainIcon pszMainIcon pszMainInstruction pszContent cButtons pButtons nDefaultButton cRadioButtons pRadioButtons nDefaultRadioButton pszVerificationText pszExpandedInformation pszExpandedControlText pszCollapsedControlText hFooterIcon pszFooterIcon pszFooter pfCallback lpCallbackData cxWidth
NET_LUID Value
IP_ADAPTER_DNS_SUFFIX Next String
IP_ADAPTER_UNICAST_ADDRESS Length Flags Next Address PrefixOrigin SuffixOrigin DadState ValidLifetime PreferredLifetime LeaseLifetime OnLinkPrefixLength
IP_ADAPTER_PREFIX Length Flags Next Address PrefixLength
IP_ADAPTER_DNS_SERVER_ADDRESS Length Reserved Next Address
IP_ADAPTER_ANYCAST_ADDRESS Next Address
IP_ADAPTER_MULTICAST_ADDRESS Next Address
IP_ADAPTER_WINS_SERVER_ADDRESS Next Address
IP_ADAPTER_GATEWAY_ADDRESS Next Address
IP_ADAPTER_ADDRESSES Length IfIndex Next AdapterName FirstUnicastAddress FirstAnycastAddress FirstMulticastAddress FirstDnsServerAddress DnsSuffix Description FriendlyName PhysicalAddress PhysicalAddressLength Flags Mtu IfType OperStatus Ipv6IfIndex ZoneIndices FirstPrefix TransmitLinkSpeed ReceiveLinkSpeed FirstWinsServerAddress FirstGatewayAddress Ipv4Metric Ipv6Metric Luid Dhcpv4Server CompartmentId NetworkGuid ConnectionType TunnelType Dhcpv6Server Dhcpv6ClientDuid Dhcpv6Iaid Dhcpv6ClientDuidLength FirstDnsSuffix
""".strip().splitlines()

def facts():
    for row in fields:
        t,*members=row.split()
        yield f'sizeof({t})'
        yield f'_Alignof({t})'
        for member in members:
            yield f'offsetof({t},{member})'
    yield from 'DIGCF_PRESENT DIGCF_ALLCLASSES DIGCF_DEVICEINTERFACE SPDRP_FRIENDLYNAME SERVICE_WIN32 SERVICE_DRIVER SERVICE_ALL_ACCESS SC_MANAGER_ALL_ACCESS WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY WINHTTP_QUERY_STATUS_CODE WINHTTP_FLAG_SECURE GAA_FLAG_INCLUDE_GATEWAYS GAA_FLAG_INCLUDE_PREFIX TDCBF_CLOSE_BUTTON TDF_ALLOW_DIALOG_CANCELLATION'.split()

def reference(cc,d):
    obj=d/'layout.o'
    src=d/'layout.c'
    src.write_text('#include "windows_api_headers.h"\n__attribute__((section(".tgeabi"),used)) const unsigned int facts[]={\n'+',\n'.join(facts())+'};\n')
    subprocess.run(cc+['-std=gnu17','-I',str(tests),'-c',str(src),'-o',str(obj)],check=True)
    b=obj.read_bytes()
    machine,n=struct.unpack_from('<HH',b)
    if machine!=0x8664:raise ValueError('x86-64 Windows COFF compiler required')
    for j in range(n):
        pos=20+40*j
        if b[pos:pos+8].rstrip(b'\0')==b'.tgeabi':
            size,offset=struct.unpack_from('<II',b,pos+16)
            count=len(list(facts()))
            if size<count*4:raise ValueError('truncated ABI section')
            return struct.unpack_from('<'+str(count)+'I',b,offset)
    raise ValueError('missing ABI section')

def checks(values):
    return ''.join(f'static_assert({key}=={v},"{key}");\n' for key,v in zip(facts(),values))

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--zig')
    parser.add_argument('--cc',default=os.getenv('GCC','gcc'))
    args=parser.parse_args()
    cc=[args.zig,'cc','-target','x86_64-windows-gnu'] if args.zig else [args.cc]
    with tempfile.TemporaryDirectory() as tmp:
        result=checks(reference(cc,Path(tmp)))
        # Compile the same function-pointer checks against the external headers.
        for flag in ('-UUNICODE','-DUNICODE=1'):
            subprocess.run(cc+['-std=gnu17','-Dstatic_assert=_Static_assert',flag,
                              '-c',str(tests/'windows_api.c'),'-o',str(Path(tmp)/'prototype.o')],check=True)
    expected=tests/'windows_api_layout.h'
    if result!=expected.read_text():
        import difflib
        print(''.join(difflib.unified_diff(expected.read_text().splitlines(True),result.splitlines(True))))
        raise SystemExit('Win64 ABI reference mismatch')
    print(len(fields),'Win64 types,',len(result.splitlines()),'ABI checks and 76 signatures OK')
