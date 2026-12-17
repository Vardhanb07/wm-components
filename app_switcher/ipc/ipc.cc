#include "ipc.h"

#include "enums.h"
#include "mango.h"
#include "niri.h"
#include "sway.h"

#include <memory>

std::unique_ptr<Ipc> createIpc(Compositor compositor) {
  switch (compositor) {
  case Compositor::SWAY:
    return std::make_unique<SwayIpc>();
  case Compositor::MANGO:
    return std::make_unique<MangoIpc>();
  case Compositor::NIRI:
    return std::make_unique<NiriIpc>();
  default:
    return nullptr;
  }
}
