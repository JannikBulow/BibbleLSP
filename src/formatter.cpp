// Copyright 2026 Jannik Laugmand Bülow

#include "BibbleLSP/formatter.h"

namespace bibblec::lsp {
    json TextEdit::serialize() const {
        return {
            {"range", range.serialize()},
            {"newText", newText}
        };
    }

    uint32_t Formatter::calculateIndentation(const ParsedDocument& doc, LspPosition position) const {
        uint32_t depth = 0;
        for (const auto& token : doc.tokens) {
            LspPosition tokenPosition = ToLspStartPosition(token.getStartLocation().line, token.getStartLocation().col);

            if (tokenPosition.line > position.line) break;

            if (tokenPosition.line == position.line) {
                if (token.getTokenType() == lexer::TokenType::RightBrace && depth > 0) {
                    depth--;
                }
                break;
            }

            if (token.getTokenType() == lexer::TokenType::LeftBrace) {
                depth++;
            } else if (token.getTokenType() == lexer::TokenType::RightBrace && depth > 0) {
                depth--;
            }
        }
        return depth;
    }

    std::string Formatter::makeIndent(uint32_t level, const FormattingOptions& options) const {
        if (options.insertSpaces) {
            return std::string(level * options.tabSize, ' ');
        }

        return std::string(level, '\t');
    }

    std::optional<TextEdit> Formatter::formatOnType(const ParsedDocument& doc, LspPosition position, const std::string& ch, const FormattingOptions& options) {
        if (ch == "\n" || ch == "}") {
            std::string_view line = doc.getLine(position.line);

            uint32_t existing = 0;
            while (existing < line.size() && (line[existing] == ' ' || line[existing] == '\t')) {
                ++existing;
            }

            if (ch == "}" && !line.substr(existing).starts_with('}')) return std::nullopt;

            const std::string indent = makeIndent(calculateIndentation(doc, position), options);

            if (line.substr(0, existing) == indent) return std::nullopt; // already correct

            return TextEdit({{position.line, 0}, {position.line, existing}}, indent);
        }

        return std::nullopt;
    }
}
