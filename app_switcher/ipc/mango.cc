#include "mango.h"
#include "ipc.h"

#include <glibmm/spawn.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <ostream>
#include <vector>

using nlohmann::json;

auto MangoIpc::getAllClients() -> std::vector<Client> {
  std::string stdout;
  std::string stderr;
  int exit_code = 0;
  Glib::spawn_command_line_sync("mmsg get all-clients", &stdout, &stderr,
                                &exit_code);

  if (!stderr.empty()) {
    std::cerr << "vappswitcher: " << stderr << std::endl;
    return {};
  }
  json out = json::parse(stdout);
  std::vector<Client> clients;
  for (const auto &client : out["clients"]) {
    clients.push_back(Client{
        .appId = client.value("appid", ""),
        .title = client.value("title", ""),
        .id = client.value("id", 0),
        .isFocused = client.value("is_focused", false),
    });
  }
  return clients;
}

void MangoIpc::activateClient(int clientId) {
  std::string stdout;
  std::string stderr;
  int exit_code = 0;
  Glib::spawn_command_line_sync("mmsg dispatch focusid client," +
                                    std::to_string(clientId),
                                &stdout, &stderr, &exit_code);
  if (!stderr.empty()) {
    std::cerr << "vappswitcher: " << stderr << std::endl;
  }
}
