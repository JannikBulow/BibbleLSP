// Copyright 2026 Jannik Laugmand Bülow

#ifndef BIBBLELSP_LSP_FORMATTER_H
#define BIBBLELSP_LSP_FORMATTER_H

#include "BibbleLSP/document_store.h"
#include "BibbleLSP/json.h"

#include <optional>

namespace bibblec::lsp {
    using json = nlohmann::json;

    struct TextEdit {
        LspRange range;
        std::string newText;

        json serialize() const;
    };

    struct FormattingOptions {
        uint32_t tabSize;
        bool insertSpaces;
    };

    class Formatter {
    public:
        uint32_t calculateIndentation(const ParsedDocument& doc, LspPosition position) const;
        std::string makeIndent(uint32_t level, const FormattingOptions& options) const;

        std::optional<TextEdit> formatOnType(const ParsedDocument& doc, LspPosition position, const std::string& ch, const FormattingOptions& options);
    };
}

#endif //BIBBLELSP_LSP_FORMATTER_H
