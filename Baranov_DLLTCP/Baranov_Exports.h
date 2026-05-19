#pragma once

#ifdef BARANOV_DLL_EXPORTS
#define BARANOV_API __declspec(dllexport)
#else
#define BARANOV_API __declspec(dllimport)
#endif

extern "C" {
    BARANOV_API bool InitServerNode();
    BARANOV_API void SendNetworkMessage(int target, int command, const wchar_t* text);
    BARANOV_API int ReceiveSyncInfo();
}