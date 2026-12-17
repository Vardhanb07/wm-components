#include "ipc.h"

#include "enums.h"
#include "mango.h"
#include "niri.h"
#include "sway.h"

#include <memory>

std::shared_ptr<Ipc> createIpc(Compositor compositor) {
  switch (compositor) {
  case Compositor::SWAY:
    return std::make_shared<SwayIpc>();
  case Compositor::MANGO:
    return std::make_shared<MangoIpc>();
  case Compositor::NIRI:
    return std::make_shared<NiriIpc>();
  default:
    return nullptr;
  }
}
