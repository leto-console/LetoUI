
#pragma once

#ifdef LETO_UI_EXPORT_LIBRARY
#include <LetoAPI_V1/LetoAPI_V1_Version.h>
#define LETO_API_V1_USE LETO_API_V1_MINOR
#endif

#if defined(_WIN32) && defined(LETO_UI_SHARED)
    #ifdef LETO_UI_EXPORT_LIBRARY
        #define LETO_UI_EXPORT __declspec(dllexport)
    #else
        #define LETO_UI_EXPORT __declspec(dllimport)
    #endif
#elif ! defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
    #define LETO_UI_EXPORT __attribute__((visibility("default")))
#else
    #define LETO_UI_EXPORT
#endif
