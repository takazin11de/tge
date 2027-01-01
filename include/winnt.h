#pragma once
#include <_wcc_win.h>


typedef double DOUBLE;
typedef DWORD ACCESS_MASK,*PACCESS_MASK;
typedef void *PSID,*PSECURITY_DESCRIPTOR;
typedef struct _LUID { DWORD LowPart; LONG HighPart; } LUID,*PLUID;
typedef struct _LUID_AND_ATTRIBUTES { LUID Luid; DWORD Attributes; } LUID_AND_ATTRIBUTES,*PLUID_AND_ATTRIBUTES;
typedef struct _SID_IDENTIFIER_AUTHORITY { BYTE Value[6]; } SID_IDENTIFIER_AUTHORITY,*PSID_IDENTIFIER_AUTHORITY;
typedef struct _SID { BYTE Revision,SubAuthorityCount; SID_IDENTIFIER_AUTHORITY IdentifierAuthority; DWORD SubAuthority[1]; } SID,*PISID;
typedef struct _SID_AND_ATTRIBUTES { PSID Sid; DWORD Attributes; } SID_AND_ATTRIBUTES,*PSID_AND_ATTRIBUTES;
typedef struct _TOKEN_USER { SID_AND_ATTRIBUTES User; } TOKEN_USER,*PTOKEN_USER;
typedef struct _TOKEN_GROUPS { DWORD GroupCount; SID_AND_ATTRIBUTES Groups[1]; } TOKEN_GROUPS,*PTOKEN_GROUPS;
typedef struct _TOKEN_PRIVILEGES { DWORD PrivilegeCount; LUID_AND_ATTRIBUTES Privileges[1]; } TOKEN_PRIVILEGES,*PTOKEN_PRIVILEGES;
typedef struct _TOKEN_OWNER { PSID Owner; } TOKEN_OWNER,*PTOKEN_OWNER;
typedef struct _TOKEN_PRIMARY_GROUP { PSID PrimaryGroup; } TOKEN_PRIMARY_GROUP,*PTOKEN_PRIMARY_GROUP;
typedef struct _TOKEN_ELEVATION { DWORD TokenIsElevated; } TOKEN_ELEVATION,*PTOKEN_ELEVATION;
typedef struct _ACL { BYTE AclRevision,Sbz1; WORD AclSize,AceCount,Sbz2; } ACL,*PACL;
typedef struct _ACE_HEADER { BYTE AceType,AceFlags; WORD AceSize; } ACE_HEADER,*PACE_HEADER;
typedef struct _ACCESS_ALLOWED_ACE { ACE_HEADER Header; ACCESS_MASK Mask; DWORD SidStart; } ACCESS_ALLOWED_ACE,*PACCESS_ALLOWED_ACE;
typedef struct _ACCESS_DENIED_ACE { ACE_HEADER Header; ACCESS_MASK Mask; DWORD SidStart; } ACCESS_DENIED_ACE,*PACCESS_DENIED_ACE;
typedef WORD SECURITY_DESCRIPTOR_CONTROL,*PSECURITY_DESCRIPTOR_CONTROL;
typedef struct _SECURITY_DESCRIPTOR { BYTE Revision,Sbz1; SECURITY_DESCRIPTOR_CONTROL Control; PSID Owner,Group; PACL Sacl,Dacl; } SECURITY_DESCRIPTOR,*PISECURITY_DESCRIPTOR;
typedef struct _GENERIC_MAPPING { ACCESS_MASK GenericRead,GenericWrite,GenericExecute,GenericAll; } GENERIC_MAPPING,*PGENERIC_MAPPING;
typedef struct _IMAGE_SECTION_HEADER {
 BYTE Name[8]; union { DWORD PhysicalAddress,VirtualSize; } Misc;
 DWORD VirtualAddress,SizeOfRawData,PointerToRawData,PointerToRelocations,PointerToLinenumbers;
 WORD NumberOfRelocations,NumberOfLinenumbers; DWORD Characteristics;
} IMAGE_SECTION_HEADER,*PIMAGE_SECTION_HEADER;
typedef struct _IMAGE_EXPORT_DIRECTORY { DWORD Characteristics,TimeDateStamp; WORD MajorVersion,MinorVersion; DWORD Name,Base,NumberOfFunctions,NumberOfNames,AddressOfFunctions,AddressOfNames,AddressOfNameOrdinals; } IMAGE_EXPORT_DIRECTORY,*PIMAGE_EXPORT_DIRECTORY;
typedef struct _IMAGE_IMPORT_DESCRIPTOR { union { DWORD Characteristics,OriginalFirstThunk; }; DWORD TimeDateStamp,ForwarderChain,Name,FirstThunk; } IMAGE_IMPORT_DESCRIPTOR,*PIMAGE_IMPORT_DESCRIPTOR;
typedef struct _IMAGE_IMPORT_BY_NAME { WORD Hint; CHAR Name[1]; } IMAGE_IMPORT_BY_NAME,*PIMAGE_IMPORT_BY_NAME;
typedef struct _IMAGE_THUNK_DATA64 { union { ULONGLONG ForwarderString,Function,Ordinal,AddressOfData; } u1; } IMAGE_THUNK_DATA64,*PIMAGE_THUNK_DATA64;
typedef IMAGE_THUNK_DATA64 IMAGE_THUNK_DATA,*PIMAGE_THUNK_DATA;
typedef struct _IMAGE_BASE_RELOCATION { DWORD VirtualAddress,SizeOfBlock; } IMAGE_BASE_RELOCATION,*PIMAGE_BASE_RELOCATION;
typedef struct _IMAGE_RESOURCE_DIRECTORY { DWORD Characteristics,TimeDateStamp; WORD MajorVersion,MinorVersion,NumberOfNamedEntries,NumberOfIdEntries; } IMAGE_RESOURCE_DIRECTORY,*PIMAGE_RESOURCE_DIRECTORY;
typedef struct _IMAGE_RESOURCE_DATA_ENTRY { DWORD OffsetToData,Size,CodePage,Reserved; } IMAGE_RESOURCE_DATA_ENTRY,*PIMAGE_RESOURCE_DATA_ENTRY;
#pragma pack(push,4)
typedef struct _IMAGE_OPTIONAL_HEADER64 {
 WORD Magic; BYTE MajorLinkerVersion,MinorLinkerVersion;
 DWORD SizeOfCode,SizeOfInitializedData,SizeOfUninitializedData,AddressOfEntryPoint,BaseOfCode;
 ULONGLONG ImageBase; DWORD SectionAlignment,FileAlignment;
 WORD MajorOperatingSystemVersion,MinorOperatingSystemVersion,MajorImageVersion,MinorImageVersion,MajorSubsystemVersion,MinorSubsystemVersion;
 DWORD Win32VersionValue,SizeOfImage,SizeOfHeaders,CheckSum; WORD Subsystem,DllCharacteristics;
 ULONGLONG SizeOfStackReserve,SizeOfStackCommit,SizeOfHeapReserve,SizeOfHeapCommit;
 DWORD LoaderFlags,NumberOfRvaAndSizes; IMAGE_DATA_DIRECTORY DataDirectory[16];
} IMAGE_OPTIONAL_HEADER64,*PIMAGE_OPTIONAL_HEADER64;
typedef struct _IMAGE_NT_HEADERS64 { DWORD Signature; IMAGE_FILE_HEADER FileHeader; IMAGE_OPTIONAL_HEADER64 OptionalHeader; } IMAGE_NT_HEADERS64,*PIMAGE_NT_HEADERS64;
#pragma pack(pop)
typedef IMAGE_OPTIONAL_HEADER64 IMAGE_OPTIONAL_HEADER,*PIMAGE_OPTIONAL_HEADER;
typedef IMAGE_NT_HEADERS64 IMAGE_NT_HEADERS,*PIMAGE_NT_HEADERS;
#define IMAGE_FIRST_SECTION(h) ((PIMAGE_SECTION_HEADER)((BYTE*)&(h)->OptionalHeader+(h)->FileHeader.SizeOfOptionalHeader))
#define IMAGE_ORDINAL64(x) ((x)&0xffff)
#define IMAGE_SNAP_BY_ORDINAL64(x) (((x)&IMAGE_ORDINAL_FLAG64)!=0)
#define IMAGE_ORDINAL IMAGE_ORDINAL64
#define IMAGE_SNAP_BY_ORDINAL IMAGE_SNAP_BY_ORDINAL64
#define Int32x32To64(a,b) ((LONGLONG)(LONG)(a)*(LONG)(b))
#define UInt32x32To64(a,b) ((ULONGLONG)(DWORD)(a)*(DWORD)(b))
#define FlagOn(a,b) ((a)&(b))
#define C_ASSERT(e) static_assert(e)
#define IMAGE_DIRECTORY_ENTRY_EXPORT 0
#define IMAGE_DIRECTORY_ENTRY_IMPORT 1
#define IMAGE_DIRECTORY_ENTRY_RESOURCE 2
#define IMAGE_DIRECTORY_ENTRY_EXCEPTION 3
#define IMAGE_DIRECTORY_ENTRY_SECURITY 4
#define IMAGE_DIRECTORY_ENTRY_BASERELOC 5
#define IMAGE_DIRECTORY_ENTRY_DEBUG 6
#define IMAGE_DIRECTORY_ENTRY_TLS 9
#define IMAGE_DIRECTORY_ENTRY_IAT 12
#define IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT 13
#define IMAGE_NUMBEROF_DIRECTORY_ENTRIES 16
#define IMAGE_SIZEOF_SECTION_HEADER 40
#define IMAGE_SIZEOF_SHORT_NAME 8
#define IMAGE_ORDINAL_FLAG64 0x8000000000000000ULL
#define IMAGE_FILE_DLL 0x2000
#define IMAGE_NT_OPTIONAL_HDR64_MAGIC 523
#define IMAGE_SCN_MEM_EXECUTE 0x20000000
#define IMAGE_SCN_MEM_READ 0x40000000
#define IMAGE_SCN_MEM_WRITE 0x80000000UL
#define TOKEN_QUERY 8
#define TOKEN_READ 0x20008
#define TOKEN_QUERY_SOURCE 16
#define SID_REVISION 1
#define ACL_REVISION 2
#define SECURITY_DESCRIPTOR_REVISION 1
