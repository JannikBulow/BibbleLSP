// Copyright 2026 Jannik Laugmand Bülow

#include "BibbleLSP/dispatcher.h"
#include "BibbleLSP/server.h"
#include "BibbleLSP/transport.h"

#include <BibbleC/type/type.h>

int main() {
    using namespace bibblec;

    Type::Init();

    lsp::Transport transport(std::cin, std::cout);
    lsp::Dispatcher dispatcher;

    lsp::Server server([&transport](const std::string& msg) {
        transport.sendMessage(msg);
    });

    server.registerHandlers(dispatcher);

    while (!server.shouldExit()) {
        try {
            std::string message = transport.readMessage();
            std::optional<std::string> response = dispatcher.dispatch(message);
            if (response.has_value()) {
                transport.sendMessage(response.value());
            }
        } catch (const lsp::TransportEOF&) {
            break; // stdin closed means editor exited
        }
    }

    return server.exitCode();
}