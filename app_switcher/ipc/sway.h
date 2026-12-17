#pragma once

#include "ipc.h"

#include <vector>

class SwayIpc : public Ipc {
public:
  std::vector<Client> getAllClients() override;
  void activateClient(int clientId) override;
};
