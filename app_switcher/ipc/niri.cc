#include "niri.h"
#include "ipc.h"

#include <glibmm/spawn.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <ostream>
#include <string>
#include <vector>

using nlohmann::json;

auto NiriIpc::getAllClients() -> std::vector<Client> {
  std::string stdout;
  std::string stderr;
  int exit_code = 0;
  Glib::spawn_command_line_sync("niri msg -j windows", &stdout, &stderr,
                                &exit_code);
  if (!stderr.empty()) {
    std::cerr << "vappswitcher: " << stderr << std::endl;
    return {};
  }

  json out = json::parse(stdout);

  std::vector<Client> clients;
  for (const auto &client : out) {
    clients.push_back(Client{
        .appId = client.value("app_id", ""),
        .title = client.value("title", ""),
        .id = client.value("id", 0),
        .isFocused = client.value("is_focused", false),
    });
  }
  return clients;
}

void NiriIpc::activateClient(int clientId) {
  std::string stdout;
  std::string stderr;
  int exit_code = 0;
  Glib::spawn_command_line_sync("niri msg action focus-window --id " +
                                    std::to_string(clientId),
                                &stdout, &stderr, &exit_code);
  if (!stderr.empty()) {
    std::cerr << "vappswitcher: " << stderr << std::endl;
  }
}
