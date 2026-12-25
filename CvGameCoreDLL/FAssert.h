#pragma once

#ifndef FASSERT_H
#define FASSERT_H

// Only compile in FAssert's if FASSERT_ENABLE is defined.  By default, however, let's key off of
// _DEBUG.  Sometimes, however, it's useful to enable asserts in release builds, and you can do that
// simply by changing the following lines to define FASSERT_ENABLE or using project settings to override
// openciv4: FAssertDlg lives in the game core and isn't exported, so the engine builds without asserts.
#if defined _DEBUG && !defined OC4_GAMECORE_IMPORT
#define FASSERT_ENABLE
#endif 

#if defined OC4_FASSERT_LOG && !defined OC4_GAMECORE_IMPORT

// openciv4: a build of the game core that writes every failed assert to stderr, once for each
// place (the CMake option OC4_GAMECORE_ASSERTS; for test runs without a window, on any platform).
// Nothing stops: the game goes on as a build without asserts does.
#include <cstdio>
inline void oc4AssertLog(const char* szExpr, const char* szMsg, const char* szFile, unsigned int uiLine)
{
	std::fprintf(stderr, "FASSERT %s:%u: %s%s%s\n", szFile, uiLine, szExpr, (szMsg ? " - " : ""), (szMsg ? szMsg : ""));
}

#define FAssert( expr )	\
{ \
	static bool bSeen = false; \
	if( !bSeen && !(expr) ) \
	{ \
		bSeen = true; \
		oc4AssertLog( #expr, 0, __FILE__, __LINE__ ); \
	} \
}

#define FAssertMsg( expr, msg ) \
{ \
	static bool bSeen = false; \
	if( !bSeen && !(expr) ) \
	{ \
		bSeen = true; \
		oc4AssertLog( #expr, msg, __FILE__, __LINE__ ); \
	} \
}

#elif defined FASSERT_ENABLE

#ifdef WIN32

bool FAssertDlg( const char*, const char*, const char*, unsigned int, bool& );

#define FAssert( expr )	\
{ \
	static bool bIgnoreAlways = false; \
	if( !bIgnoreAlways && !(expr) ) \
{ \
	if( FAssertDlg( #expr, 0, __FILE__, __LINE__, bIgnoreAlways ) ) \
{ __debugbreak(); } \
} \
}

#define FAssertMsg( expr, msg ) \
{ \
	static bool bIgnoreAlways = false; \
	if( !bIgnoreAlways && !(expr) ) \
{ \
	if( FAssertDlg( #expr, msg, __FILE__, __LINE__, bIgnoreAlways ) ) \
{ __debugbreak(); } \
} \
}

#else
// Non Win32 platforms--just use built-in FAssert
#define FAssert( expr )	FAssert( expr )
#define FAssertMsg( expr, msg )	FAssert( expr )

#endif

#else
// FASSERT_ENABLE not defined
#define FAssert( expr )
#define FAssertMsg( expr, msg )

#endif

#endif // FASSERT_H
