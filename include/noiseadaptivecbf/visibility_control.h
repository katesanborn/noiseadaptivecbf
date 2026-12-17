#ifndef NOISEADAPTIVECBF__VISIBILITY_CONTROL_H_
#define NOISEADAPTIVECBF__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define NOISEADAPTIVECBF_EXPORT __attribute__ ((dllexport))
    #define NOISEADAPTIVECBF_IMPORT __attribute__ ((dllimport))
  #else
    #define NOISEADAPTIVECBF_EXPORT __declspec(dllexport)
    #define NOISEADAPTIVECBF_IMPORT __declspec(dllimport)
  #endif
  #ifdef NOISEADAPTIVECBF_BUILDING_LIBRARY
    #define NOISEADAPTIVECBF_PUBLIC NOISEADAPTIVECBF_EXPORT
  #else
    #define NOISEADAPTIVECBF_PUBLIC NOISEADAPTIVECBF_IMPORT
  #endif
  #define NOISEADAPTIVECBF_PUBLIC_TYPE NOISEADAPTIVECBF_PUBLIC
  #define NOISEADAPTIVECBF_LOCAL
#else
  #define NOISEADAPTIVECBF_EXPORT __attribute__ ((visibility("default")))
  #define NOISEADAPTIVECBF_IMPORT
  #if __GNUC__ >= 4
    #define NOISEADAPTIVECBF_PUBLIC __attribute__ ((visibility("default")))
    #define NOISEADAPTIVECBF_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define NOISEADAPTIVECBF_PUBLIC
    #define NOISEADAPTIVECBF_LOCAL
  #endif
  #define NOISEADAPTIVECBF_PUBLIC_TYPE
#endif
#endif  // NOISEADAPTIVECBF__VISIBILITY_CONTROL_H_
// Generated 16-Dec-2026 15:55:37
// Copyright 2019-2020 The MathWorks, Inc.
