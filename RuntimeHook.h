#pragma once
#import <Foundation/Foundation.h>
#import <objc/runtime.h>
#import <dlfcn.h>
#include <string.h>

// Normalize an ObjC type encoding for comparison: drop leading qualifiers,
// drop quoted field names, and canonicalize integer encodings by width so
// that signedness/BOOL-vs-char variance across compilers does not matter.
// Width differences still mismatch, which keeps the check meaningful.
static inline void WCDNormalizeType(const char *src, char *dst, size_t cap) {
    size_t out = 0;
    if (!src) {
        if (cap) dst[0] = '\0';
        return;
    }
    while (*src && strchr("rnNoORV", *src)) src++;
    BOOL inQuotes = NO;
    for (; *src && out + 1 < cap; src++) {
        if (*src == '"') {
            inQuotes = !inQuotes;
            continue;
        }
        if (inQuotes) continue;
        dst[out++] = *src;
    }
    dst[out] = '\0';
    if (out == 1) {
        switch (dst[0]) {
            case 'q': case 'Q': case 'l': case 'L': dst[0] = 'q'; break;
            case 'i': case 'I': dst[0] = 'i'; break;
            case 's': case 'S': dst[0] = 's'; break;
            case 'c': case 'C': case 'B': dst[0] = 'B'; break;
            default: break;
        }
    }
}

static inline BOOL WCDTypesEqual(const char *a, const char *b) {
    char na[256], nb[256];
    WCDNormalizeType(a, na, sizeof(na));
    WCDNormalizeType(b, nb, sizeof(nb));
    return strcmp(na, nb) == 0;
}

// Verify a method's full signature: argument count, return type, and every
// argument type. `arguments` holds count-2 encodings (self/_cmd excluded);
// pass NULL only when count is 2.
static inline BOOL WCDMethodMatchesFull(Method method, const char *result,
                                        unsigned count, const char *const *arguments) {
    if (!method || method_getNumberOfArguments(method) != count) return NO;
    if (count > 2 && !arguments) return NO;
    char type[256];
    method_getReturnType(method, type, sizeof(type));
    if (result && !WCDTypesEqual(type, result)) return NO;
    for (unsigned index = 2; index < count; index++) {
        method_getArgumentType(method, index, type, sizeof(type));
        if (!WCDTypesEqual(type, arguments[index - 2])) return NO;
    }
    return YES;
}

static inline BOOL WCDMethodMatches(Method method, const char *result,
                                    unsigned count, const char *argument) {
    if (count == 3 && argument) {
        const char *arguments[] = {argument};
        return WCDMethodMatchesFull(method, result, count, arguments);
    }
    return WCDMethodMatchesFull(method, result, count, NULL);
}

static inline BOOL WCDInstallMethod(Class cls, SEL selector, IMP replacement,
                                    IMP *original, const char *result,
                                    unsigned count, const char *const *arguments) {
    if (!cls || *original) return NO;
    Method method = class_getInstanceMethod(cls, selector);
    if (!WCDMethodMatchesFull(method, result, count, arguments)) return NO;
    typedef void (*HookMessage)(Class, SEL, IMP, IMP *);
    HookMessage hook = (HookMessage)dlsym(RTLD_DEFAULT, "MSHookMessageEx");
    if (hook) {
        hook(cls, selector, replacement, original);
    } else {
        *original = method_getImplementation(method);
        if (!class_addMethod(cls, selector, replacement, method_getTypeEncoding(method))) {
            *original = method_setImplementation(method, replacement);
        }
    }
    return *original != NULL;
}
