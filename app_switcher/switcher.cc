#include "switcher.h"
#include "enums.h"
#include "ipc.h"

Switcher::Switcher(Compositor compositor) : ipc(createIpc(compositor)) {}

Switcher::~Switcher() {}
