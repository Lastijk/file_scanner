#pragma once

#if defined(_WIN32)
  #if defined(SCANNERLIB_EXPORTS)
    #define SCANNER_API __declspec(dllexport)
  #else
    #define SCANNER_API __declspec(dllimport)
  #endif
#else
  #define SCANNER_API
#endif


