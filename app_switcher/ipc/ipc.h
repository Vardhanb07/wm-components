#pragma once

#include "enums.h"

#include <memory>
#include <string>
#include <vector>

struct Client {
  std::string appId;
  std::string title;
  int id;
  bool isFocused;
};

class Ipc {
public:
  virtual ~Ipc() = default;

  Ipc(const Ipc &) = delete;
  Ipc &operator=(const Ipc &) = delete;
  Ipc(Ipc &&) = delete;
  Ipc &operator=(Ipc &&) = delete;

  virtual std::vector<Client> getAllClients() = 0;
  virtual void activateClient(int clientId) = 0;

protected:
  Ipc() = default;
};

std::unique_ptr<Ipc> createIpc(Compositor compositor);
