// Copyright 2026 Jannik Laugmand Bülow

#ifndef BIBBLELSP_LSP_URI_H
#define BIBBLELSP_LSP_URI_H

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <uriparser/Uri.h>

#include <cstring>
#include <filesystem>
#include <string>

namespace bibblec::lsp {
#ifdef _WIN32
    namespace win32 {
        inline std::string WideToUtf8(const std::wstring& wide) {
            if (wide.empty()) return {};

            const int size = WideCharToMultiByte(
                CP_UTF8,
                WC_ERR_INVALID_CHARS,
                wide.c_str(),
                static_cast<int>(wide.size()),
                nullptr,
                0,
                nullptr,
                nullptr
            );

            if (size <= 0) throw std::runtime_error("failed to convert wstring to utf-8");

            std::string utf8(static_cast<std::size_t>(size), '\0');
            const int converted = WideCharToMultiByte(
                CP_UTF8,
                WC_ERR_INVALID_CHARS,
                wide.c_str(),
                static_cast<int>(wide.size()),
                utf8.data(),
                size,
                nullptr,
                nullptr
            );

            if (converted <= 0) throw std::runtime_error("failed to convert wstring to utf-8");

            return utf8;
        }

        inline std::wstring Utf8ToWide(const std::string& utf8) {
            if (utf8.empty()) return {};

            const int size = MultiByteToWideChar(
                CP_UTF8,
                MB_ERR_INVALID_CHARS,
                utf8.c_str(),
                static_cast<int>(utf8.size()),
                nullptr,
                0
            );

            if (size <= 0) throw std::runtime_error("failed to convert utf-8 to wstring");

            std::wstring wide(static_cast<std::size_t>(size), L'\0');
            const int converted = MultiByteToWideChar(
                CP_UTF8,
                MB_ERR_INVALID_CHARS,
                utf8.c_str(),
                static_cast<int>(utf8.size()),
                wide.data(),
                size
            );

            if (converted <= 0)
                throw std::runtime_error("failed to convert utf-8 to wstring");

            return wide;
        }
    }
#endif

    inline std::string PathToFileUri(const std::filesystem::path& path) {
#ifdef _WIN32
        const std::wstring native = path.wstring();
        std::wstring wideResult(native.size() * 3 + 8, L'\0');

        const int error = uriWindowsFilenameToUriStringW(
            native.c_str(),
            wideResult.data()
        );

        if (error != URI_SUCCESS)
            throw std::runtime_error("failed to convert path to uri");

        wideResult.resize(
            std::wcslen(wideResult.c_str())
        );

        return win32::WideToUtf8(wideResult);
#else
        const auto native = path.native();
        std::string result(native.size() * 3 + 8, '\0');

        const int error = uriUnixFilenameToUriStringA(
            native.c_str(),
            result.data()
        );

        if (error != URI_SUCCESS)
            throw std::runtime_error("failed to convert path to uri");

        result.resize(std::strlen(result.c_str()));
        return result;
#endif
    }

    inline std::filesystem::path UriToPath(const std::string& uri) {
#ifdef _WIN32
        const std::wstring wideUri = win32::Utf8ToWide(uri);
        std::wstring result(wideUri.size() + 1, L'\0');

        const int error = uriUriStringToWindowsFilenameW(
            wideUri.c_str(),
            result.data()
        );

        if (error != URI_SUCCESS)
            throw std::runtime_error("failed to convert uri to path");

        result.resize(
            std::wcslen(result.c_str())
        );

        return std::filesystem::path(result);
#else
        std::string result(uri.size() + 1, '\0');

        const int error = uriUriStringToUnixFilenameA(
            uri.c_str(),
            result.data()
        );

        if (error != URI_SUCCESS)
            throw std::runtime_error("failed to convert uri to path");

        result.resize(std::char_traits<char>::length(result.c_str()));
        return std::filesystem::path(result);
#endif
    }
}

#endif //BIBBLELSP_LSP_URI_H
