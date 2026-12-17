#pragma once

#include "ipc.h"

#include <vector>

class NiriIpc : public Ipc {
public:
  std::vector<Client> getAllClients() override;
  void activateClient(int clientId) override;
};
