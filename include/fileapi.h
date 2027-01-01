#pragma wcc_lib kernel32
#pragma once
#include <_wcc_win.h>
typedef struct _OVERLAPPED{ULONG_PTR Internal,InternalHigh;union {struct {DWORD Offset,OffsetHigh;};PVOID Pointer;};HANDLE hEvent;}OVERLAPPED;
HANDLE CreateFileW(LPCWSTR,DWORD,DWORD,LPSECURITY_ATTRIBUTES,DWORD,DWORD,HANDLE);
BOOL ReadFile(HANDLE,LPVOID,DWORD,LPDWORD,OVERLAPPED*);
BOOL WriteFile(HANDLE,LPCVOID,DWORD,LPDWORD,OVERLAPPED*);
BOOL DeleteFileW(LPCWSTR);
BOOL CopyFileW(LPCWSTR,LPCWSTR,BOOL);
BOOL CreateDirectoryW(LPCWSTR,LPSECURITY_ATTRIBUTES);
DWORD GetFileAttributesW(LPCWSTR);

#define FILE_ATTRIBUTE_NORMAL 128
#define OPEN_ALWAYS 4
#define OPEN_EXISTING 3
#define CREATE_ALWAYS 2
#define FILE_SHARE_WRITE 2
#define FILE_SHARE_READ 1
#define GENERIC_WRITE 0x40000000UL
#define GENERIC_READ 0x80000000UL

typedef const FILETIME *LPCFILETIME;
typedef OVERLAPPED *LPOVERLAPPED,*POVERLAPPED;
typedef struct {DWORD dwFileAttributes; FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime;DWORD nFileSizeHigh,nFileSizeLow;} WIN32_FILE_ATTRIBUTE_DATA;
typedef struct {DWORD dwFileAttributes;FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime; DWORD dwVolumeSerialNumber,nFileSizeHigh,nFileSizeLow,nNumberOfLinks,nFileIndexHigh,nFileIndexLow;} BY_HANDLE_FILE_INFORMATION;
typedef BY_HANDLE_FILE_INFORMATION *LPBY_HANDLE_FILE_INFORMATION;
typedef enum {GetFileExInfoStandard,GetFileExMaxInfoLevel} GET_FILEEX_INFO_LEVELS;

typedef struct _WIN32_FIND_DATAA {DWORD dwFileAttributes;FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime;DWORD nFileSizeHigh,nFileSizeLow,dwReserved0,dwReserved1;CHAR cFileName[260],cAlternateFileName[14];} WIN32_FIND_DATAA,*LPWIN32_FIND_DATAA,*PWIN32_FIND_DATAA;

typedef struct _WIN32_FIND_DATAW {DWORD dwFileAttributes;FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime;DWORD nFileSizeHigh,nFileSizeLow,dwReserved0,dwReserved1;WCHAR cFileName[260],cAlternateFileName[14];} WIN32_FIND_DATAW,*LPWIN32_FIND_DATAW,*PWIN32_FIND_DATAW;

#ifdef UNICODE
typedef WIN32_FIND_DATAW WIN32_FIND_DATA;
typedef LPWIN32_FIND_DATAW LPWIN32_FIND_DATA;
typedef PWIN32_FIND_DATAW PWIN32_FIND_DATA;
#else
typedef WIN32_FIND_DATAA WIN32_FIND_DATA;
typedef LPWIN32_FIND_DATAA LPWIN32_FIND_DATA;
typedef PWIN32_FIND_DATAA PWIN32_FIND_DATA;
#endif

HANDLE FindFirstFileA(LPCSTR,LPWIN32_FIND_DATAA);
HANDLE FindFirstFileW(LPCWSTR,LPWIN32_FIND_DATAW);
BOOL FindNextFileA(HANDLE,LPWIN32_FIND_DATAA);
BOOL FindNextFileW(HANDLE,LPWIN32_FIND_DATAW);
BOOL FindClose(HANDLE);
BOOL RemoveDirectoryA(LPCSTR);
BOOL RemoveDirectoryW(LPCWSTR);
BOOL MoveFileA(LPCSTR,LPCSTR);
BOOL MoveFileW(LPCWSTR,LPCWSTR);
BOOL MoveFileExA(LPCSTR,LPCSTR,DWORD);
BOOL MoveFileExW(LPCWSTR,LPCWSTR,DWORD);
BOOL SetFileAttributesA(LPCSTR,DWORD);
BOOL SetFileAttributesW(LPCWSTR,DWORD);
BOOL GetFileAttributesExA(LPCSTR,GET_FILEEX_INFO_LEVELS,LPVOID);
BOOL GetFileAttributesExW(LPCWSTR,GET_FILEEX_INFO_LEVELS,LPVOID);
DWORD GetFullPathNameA(LPCSTR,DWORD,LPSTR,LPSTR*);
DWORD GetFullPathNameW(LPCWSTR,DWORD,LPWSTR,LPWSTR*);
DWORD GetShortPathNameA(LPCSTR,LPSTR,DWORD);
DWORD GetShortPathNameW(LPCWSTR,LPWSTR,DWORD);
DWORD GetLongPathNameA(LPCSTR,LPSTR,DWORD);
DWORD GetLongPathNameW(LPCWSTR,LPWSTR,DWORD);
DWORD GetTempPathA(DWORD,LPSTR);
DWORD GetTempPathW(DWORD,LPWSTR);
UINT GetTempFileNameA(LPCSTR,LPCSTR,UINT,LPSTR);
UINT GetTempFileNameW(LPCWSTR,LPCWSTR,UINT,LPWSTR);
BOOL GetDiskFreeSpaceExA(LPCSTR,PULARGE_INTEGER,PULARGE_INTEGER,PULARGE_INTEGER);
BOOL GetDiskFreeSpaceExW(LPCWSTR,PULARGE_INTEGER,PULARGE_INTEGER,PULARGE_INTEGER);
BOOL GetDiskFreeSpaceA(LPCSTR,LPDWORD,LPDWORD,LPDWORD,LPDWORD);
BOOL GetDiskFreeSpaceW(LPCWSTR,LPDWORD,LPDWORD,LPDWORD,LPDWORD);
UINT GetDriveTypeA(LPCSTR);
UINT GetDriveTypeW(LPCWSTR);
DWORD GetLogicalDrives(void);
DWORD GetLogicalDriveStringsA(DWORD,LPSTR);
DWORD GetLogicalDriveStringsW(DWORD,LPWSTR);
BOOL GetFileInformationByHandle(HANDLE,LPBY_HANDLE_FILE_INFORMATION);
DWORD GetFileSize(HANDLE,LPDWORD);
BOOL GetFileSizeEx(HANDLE,PLARGE_INTEGER);
DWORD GetFileType(HANDLE);
DWORD SetFilePointer(HANDLE,LONG,PLONG,DWORD);
BOOL SetFilePointerEx(HANDLE,LARGE_INTEGER,PLARGE_INTEGER,DWORD);
BOOL SetEndOfFile(HANDLE);
BOOL FlushFileBuffers(HANDLE);
BOOL GetFileTime(HANDLE,LPFILETIME,LPFILETIME,LPFILETIME);
BOOL SetFileTime(HANDLE,LPCFILETIME,LPCFILETIME,LPCFILETIME);
BOOL LockFile(HANDLE,DWORD,DWORD,DWORD,DWORD);
BOOL UnlockFile(HANDLE,DWORD,DWORD,DWORD,DWORD);

#define CREATE_NEW 1
#define TRUNCATE_EXISTING 5
#define FILE_SHARE_DELETE 4
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define FILE_END 2
#define INVALID_FILE_SIZE 0xffffffffUL
#define INVALID_FILE_ATTRIBUTES 0xffffffffUL
#define INVALID_SET_FILE_POINTER 0xffffffffUL
#define FILE_ATTRIBUTE_READONLY 1
#define FILE_ATTRIBUTE_HIDDEN 2
#define FILE_ATTRIBUTE_SYSTEM 4
#define FILE_ATTRIBUTE_DIRECTORY 16
#define FILE_ATTRIBUTE_ARCHIVE 32
#define FILE_ATTRIBUTE_DEVICE 64
#define FILE_ATTRIBUTE_TEMPORARY 256
#define FILE_ATTRIBUTE_SPARSE_FILE 512
#define FILE_ATTRIBUTE_REPARSE_POINT 1024
#define FILE_ATTRIBUTE_COMPRESSED 2048
#define FILE_ATTRIBUTE_OFFLINE 4096
#define FILE_ATTRIBUTE_NOT_CONTENT_INDEXED 8192
#define FILE_ATTRIBUTE_ENCRYPTED 16384
#define FILE_FLAG_WRITE_THROUGH 0x80000000UL
#define FILE_FLAG_OVERLAPPED 0x40000000UL
#define FILE_FLAG_NO_BUFFERING 0x20000000UL
#define FILE_FLAG_RANDOM_ACCESS 0x10000000UL
#define FILE_FLAG_SEQUENTIAL_SCAN 0x08000000UL
#define FILE_FLAG_DELETE_ON_CLOSE 0x04000000UL
#define FILE_FLAG_BACKUP_SEMANTICS 0x02000000UL
#define FILE_TYPE_UNKNOWN 0
#define FILE_TYPE_DISK 1
#define FILE_TYPE_CHAR 2
#define FILE_TYPE_PIPE 3
#define GENERIC_ALL 0x10000000UL
#define GENERIC_EXECUTE 0x20000000UL
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_COPY_ALLOWED 2
#define MOVEFILE_WRITE_THROUGH 8
#define DRIVE_UNKNOWN 0
#define DRIVE_NO_ROOT_DIR 1
#define DRIVE_REMOVABLE 2
#define DRIVE_FIXED 3
#define DRIVE_REMOTE 4
#define DRIVE_CDROM 5
#define DRIVE_RAMDISK 6

HANDLE CreateFileA(LPCSTR,DWORD,DWORD,LPSECURITY_ATTRIBUTES,DWORD,DWORD,HANDLE);

BOOL DeleteFileA(LPCSTR);

BOOL CopyFileA(LPCSTR,LPCSTR,BOOL);

BOOL CreateDirectoryA(LPCSTR,LPSECURITY_ATTRIBUTES);

DWORD GetFileAttributesA(LPCSTR);

#ifdef UNICODE
#define CreateFile CreateFileW
#define DeleteFile DeleteFileW
#define CopyFile CopyFileW
#define CreateDirectory CreateDirectoryW
#define GetFileAttributes GetFileAttributesW
#define FindFirstFile FindFirstFileW
#define FindNextFile FindNextFileW
#define RemoveDirectory RemoveDirectoryW
#define MoveFile MoveFileW
#define MoveFileEx MoveFileExW
#define SetFileAttributes SetFileAttributesW
#define GetFileAttributesEx GetFileAttributesExW
#define GetFullPathName GetFullPathNameW
#define GetShortPathName GetShortPathNameW
#define GetLongPathName GetLongPathNameW
#define GetTempPath GetTempPathW
#define GetTempFileName GetTempFileNameW
#define GetDiskFreeSpaceEx GetDiskFreeSpaceExW
#define GetDiskFreeSpace GetDiskFreeSpaceW
#define GetDriveType GetDriveTypeW
#define GetLogicalDriveStrings GetLogicalDriveStringsW
#else
#define CreateFile CreateFileA
#define DeleteFile DeleteFileA
#define CopyFile CopyFileA
#define CreateDirectory CreateDirectoryA
#define GetFileAttributes GetFileAttributesA
#define FindFirstFile FindFirstFileA
#define FindNextFile FindNextFileA
#define RemoveDirectory RemoveDirectoryA
#define MoveFile MoveFileA
#define MoveFileEx MoveFileExA
#define SetFileAttributes SetFileAttributesA
#define GetFileAttributesEx GetFileAttributesExA
#define GetFullPathName GetFullPathNameA
#define GetShortPathName GetShortPathNameA
#define GetLongPathName GetLongPathNameA
#define GetTempPath GetTempPathA
#define GetTempFileName GetTempFileNameA
#define GetDiskFreeSpaceEx GetDiskFreeSpaceExA
#define GetDiskFreeSpace GetDiskFreeSpaceA
#define GetDriveType GetDriveTypeA
#define GetLogicalDriveStrings GetLogicalDriveStringsA
#endif

typedef enum _FINDEX_INFO_LEVELS {
 FindExInfoStandard=0, FindExInfoBasic=1, FindExInfoMaxInfoLevel=2
} FINDEX_INFO_LEVELS;
typedef enum _FINDEX_SEARCH_OPS {
 FindExSearchNameMatch=0, FindExSearchLimitToDirectories=1,
 FindExSearchLimitToDevices=2, FindExSearchMaxSearchOp=3
} FINDEX_SEARCH_OPS;
typedef enum _STREAM_INFO_LEVELS { FindStreamInfoStandard=0, FindStreamInfoMaxInfoLevel=1 } STREAM_INFO_LEVELS;
typedef enum _FILE_INFO_BY_HANDLE_CLASS {
 FileBasicInfo, FileStandardInfo, FileNameInfo, FileRenameInfo, FileDispositionInfo,
 FileAllocationInfo, FileEndOfFileInfo, FileStreamInfo, FileCompressionInfo,
 FileAttributeTagInfo, FileIdBothDirectoryInfo, FileIdBothDirectoryRestartInfo,
 FileIoPriorityHintInfo, FileRemoteProtocolInfo, FileFullDirectoryInfo,
 FileFullDirectoryRestartInfo, FileStorageInfo, FileAlignmentInfo, FileIdInfo,
 FileIdExtdDirectoryInfo, FileIdExtdDirectoryRestartInfo, FileDispositionInfoEx,
 FileRenameInfoEx, FileCaseSensitiveInfo, FileNormalizedNameInfo, MaximumFileInfoByHandleClass
} FILE_INFO_BY_HANDLE_CLASS,*PFILE_INFO_BY_HANDLE_CLASS;
typedef struct _WIN32_FIND_STREAM_DATA {
 LARGE_INTEGER StreamSize; WCHAR cStreamName[MAX_PATH+36];
} WIN32_FIND_STREAM_DATA,*PWIN32_FIND_STREAM_DATA,*LPWIN32_FIND_STREAM_DATA;
typedef struct _CREATEFILE2_EXTENDED_PARAMETERS {
 DWORD dwSize,dwFileAttributes,dwFileFlags,dwSecurityQosFlags;
 LPSECURITY_ATTRIBUTES lpSecurityAttributes; HANDLE hTemplateFile;
} CREATEFILE2_EXTENDED_PARAMETERS,*PCREATEFILE2_EXTENDED_PARAMETERS;
typedef void (*LPOVERLAPPED_COMPLETION_ROUTINE)(DWORD,DWORD,LPOVERLAPPED);
typedef union _FILE_SEGMENT_ELEMENT { PVOID Buffer; ULONGLONG Alignment; } FILE_SEGMENT_ELEMENT,*PFILE_SEGMENT_ELEMENT;
typedef CREATEFILE2_EXTENDED_PARAMETERS *LPCREATEFILE2_EXTENDED_PARAMETERS;
HANDLE CreateFile2(LPCWSTR,DWORD,DWORD,DWORD,LPCREATEFILE2_EXTENDED_PARAMETERS);
BOOL AreFileApisANSI(void);
void SetFileApisToANSI(void);
void SetFileApisToOEM(void);
HANDLE FindFirstFileExA(LPCSTR,FINDEX_INFO_LEVELS,LPVOID,FINDEX_SEARCH_OPS,LPVOID,DWORD);
HANDLE FindFirstFileExW(LPCWSTR,FINDEX_INFO_LEVELS,LPVOID,FINDEX_SEARCH_OPS,LPVOID,DWORD);
HANDLE FindFirstStreamW(LPCWSTR,STREAM_INFO_LEVELS,LPVOID,DWORD);
BOOL FindNextStreamW(HANDLE,LPVOID);
HANDLE FindFirstFileNameW(LPCWSTR,DWORD,LPDWORD,PWSTR);
BOOL FindNextFileNameW(HANDLE,LPDWORD,PWSTR);
HANDLE FindFirstChangeNotificationA(LPCSTR,BOOL,DWORD);
HANDLE FindFirstChangeNotificationW(LPCWSTR,BOOL,DWORD);
BOOL FindNextChangeNotification(HANDLE);
BOOL FindCloseChangeNotification(HANDLE);
DWORD GetCompressedFileSizeA(LPCSTR,LPDWORD);
DWORD GetCompressedFileSizeW(LPCWSTR,LPDWORD);
DWORD GetFinalPathNameByHandleA(HANDLE,LPSTR,DWORD,DWORD);
DWORD GetFinalPathNameByHandleW(HANDLE,LPWSTR,DWORD,DWORD);
DWORD GetTempPath2A(DWORD,LPSTR);
DWORD GetTempPath2W(DWORD,LPWSTR);
BOOL GetVolumeInformationA(LPCSTR,LPSTR,DWORD,LPDWORD,LPDWORD,LPDWORD,LPSTR,DWORD);
BOOL GetVolumeInformationW(LPCWSTR,LPWSTR,DWORD,LPDWORD,LPDWORD,LPDWORD,LPWSTR,DWORD);
BOOL GetVolumeInformationByHandleW(HANDLE,LPWSTR,DWORD,LPDWORD,LPDWORD,LPDWORD,LPWSTR,DWORD);
BOOL GetVolumePathNameA(LPCSTR,LPSTR,DWORD);
BOOL GetVolumePathNameW(LPCWSTR,LPWSTR,DWORD);
BOOL GetVolumeNameForVolumeMountPointA(LPCSTR,LPSTR,DWORD);
BOOL GetVolumeNameForVolumeMountPointW(LPCWSTR,LPWSTR,DWORD);
BOOL GetVolumePathNamesForVolumeNameA(LPCSTR,LPSTR,DWORD,PDWORD);
BOOL GetVolumePathNamesForVolumeNameW(LPCWSTR,LPWSTR,DWORD,PDWORD);
HANDLE FindFirstVolumeA(LPSTR,DWORD);
HANDLE FindFirstVolumeW(LPWSTR,DWORD);
BOOL FindNextVolumeA(HANDLE,LPSTR,DWORD);
BOOL FindNextVolumeW(HANDLE,LPWSTR,DWORD);
BOOL FindVolumeClose(HANDLE);
HANDLE FindFirstVolumeMountPointA(LPCSTR,LPSTR,DWORD);
HANDLE FindFirstVolumeMountPointW(LPCWSTR,LPWSTR,DWORD);
BOOL FindNextVolumeMountPointA(HANDLE,LPSTR,DWORD);
BOOL FindNextVolumeMountPointW(HANDLE,LPWSTR,DWORD);
BOOL FindVolumeMountPointClose(HANDLE);
BOOL SetVolumeMountPointA(LPCSTR,LPCSTR);
BOOL SetVolumeMountPointW(LPCWSTR,LPCWSTR);
BOOL DeleteVolumeMountPointA(LPCSTR);
BOOL DeleteVolumeMountPointW(LPCWSTR);
BOOL SetVolumeLabelA(LPCSTR,LPCSTR);
BOOL SetVolumeLabelW(LPCWSTR,LPCWSTR);
DWORD QueryDosDeviceA(LPCSTR,LPSTR,DWORD);
DWORD QueryDosDeviceW(LPCWSTR,LPWSTR,DWORD);
BOOL DefineDosDeviceA(DWORD,LPCSTR,LPCSTR);
BOOL DefineDosDeviceW(DWORD,LPCWSTR,LPCWSTR);
BOOL LockFileEx(HANDLE,DWORD,DWORD,DWORD,DWORD,LPOVERLAPPED);
BOOL UnlockFileEx(HANDLE,DWORD,DWORD,DWORD,LPOVERLAPPED);
BOOL SetFileInformationByHandle(HANDLE,FILE_INFO_BY_HANDLE_CLASS,LPVOID,DWORD);
BOOL SetFileValidData(HANDLE,LONGLONG);
BOOL ReadFileEx(HANDLE,LPVOID,DWORD,LPOVERLAPPED,LPOVERLAPPED_COMPLETION_ROUTINE);
BOOL WriteFileEx(HANDLE,LPCVOID,DWORD,LPOVERLAPPED,LPOVERLAPPED_COMPLETION_ROUTINE);
BOOL ReadFileScatter(HANDLE,FILE_SEGMENT_ELEMENT*,DWORD,LPDWORD,LPOVERLAPPED);
BOOL WriteFileGather(HANDLE,FILE_SEGMENT_ELEMENT*,DWORD,LPDWORD,LPOVERLAPPED);
#ifdef UNICODE
#define FindFirstFileEx FindFirstFileExW
#define FindFirstChangeNotification FindFirstChangeNotificationW
#define GetCompressedFileSize GetCompressedFileSizeW
#define GetFinalPathNameByHandle GetFinalPathNameByHandleW
#define GetTempPath2 GetTempPath2W
#define GetVolumeInformation GetVolumeInformationW
#define GetVolumePathName GetVolumePathNameW
#define GetVolumeNameForVolumeMountPoint GetVolumeNameForVolumeMountPointW
#define GetVolumePathNamesForVolumeName GetVolumePathNamesForVolumeNameW
#define FindFirstVolume FindFirstVolumeW
#define FindNextVolume FindNextVolumeW
#define FindFirstVolumeMountPoint FindFirstVolumeMountPointW
#define FindNextVolumeMountPoint FindNextVolumeMountPointW
#define SetVolumeMountPoint SetVolumeMountPointW
#define DeleteVolumeMountPoint DeleteVolumeMountPointW
#define SetVolumeLabel SetVolumeLabelW
#define QueryDosDevice QueryDosDeviceW
#define DefineDosDevice DefineDosDeviceW
#else
#define FindFirstFileEx FindFirstFileExA
#define FindFirstChangeNotification FindFirstChangeNotificationA
#define GetCompressedFileSize GetCompressedFileSizeA
#define GetFinalPathNameByHandle GetFinalPathNameByHandleA
#define GetTempPath2 GetTempPath2A
#define GetVolumeInformation GetVolumeInformationA
#define GetVolumePathName GetVolumePathNameA
#define GetVolumeNameForVolumeMountPoint GetVolumeNameForVolumeMountPointA
#define GetVolumePathNamesForVolumeName GetVolumePathNamesForVolumeNameA
#define FindFirstVolume FindFirstVolumeA
#define FindNextVolume FindNextVolumeA
#define FindFirstVolumeMountPoint FindFirstVolumeMountPointA
#define FindNextVolumeMountPoint FindNextVolumeMountPointA
#define SetVolumeMountPoint SetVolumeMountPointA
#define DeleteVolumeMountPoint DeleteVolumeMountPointA
#define SetVolumeLabel SetVolumeLabelA
#define QueryDosDevice QueryDosDeviceA
#define DefineDosDevice DefineDosDeviceA
#endif
#define FIND_FIRST_EX_CASE_SENSITIVE 1
#define FIND_FIRST_EX_LARGE_FETCH 2
#define FIND_FIRST_EX_ON_DISK_ENTRIES_ONLY 4
#define LOCKFILE_FAIL_IMMEDIATELY 1
#define LOCKFILE_EXCLUSIVE_LOCK 2
#define FILE_NAME_NORMALIZED 0
#define FILE_NAME_OPENED 8
#define VOLUME_NAME_DOS 0
#define VOLUME_NAME_GUID 1
#define VOLUME_NAME_NT 2
#define VOLUME_NAME_NONE 4
#define FILE_NOTIFY_CHANGE_FILE_NAME 1
#define FILE_NOTIFY_CHANGE_DIR_NAME 2
#define FILE_NOTIFY_CHANGE_ATTRIBUTES 4
#define FILE_NOTIFY_CHANGE_SIZE 8
#define FILE_NOTIFY_CHANGE_LAST_WRITE 16
#define FILE_NOTIFY_CHANGE_LAST_ACCESS 32
#define FILE_NOTIFY_CHANGE_CREATION 64
#define FILE_NOTIFY_CHANGE_SECURITY 256
#define FILE_ACTION_ADDED 1
#define FILE_ACTION_REMOVED 2
#define FILE_ACTION_MODIFIED 3
#define FILE_ACTION_RENAMED_OLD_NAME 4
#define FILE_ACTION_RENAMED_NEW_NAME 5
#define DDD_RAW_TARGET_PATH 1
#define DDD_REMOVE_DEFINITION 2
#define DDD_EXACT_MATCH_ON_REMOVE 4
#define DDD_NO_BROADCAST_SYSTEM 8
#define FILE_FLAG_POSIX_SEMANTICS 0x01000000
#define FILE_FLAG_OPEN_REPARSE_POINT 0x00200000
#define FILE_FLAG_OPEN_NO_RECALL 0x00100000
