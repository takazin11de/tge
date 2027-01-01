#ifdef BUILD_DLL
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
API extern int counter;
API extern int empty;
API void increment(void);
