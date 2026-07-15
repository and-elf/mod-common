#include "mod_common_loader.h"

// mod-common ships only header-only shared code (the brand taxonomy and the injected-dependency
// interfaces under src/branding/common/). It has no runtime scripts to register with the ScriptMgr,
// so this entrypoint is deliberately empty. Keeping it lets mod-common build cleanly as a normal
// AzerothCore script module (static or dynamic) while its real value is exposed as the header-only
// INTERFACE target that consumers link (see mod-common.cmake and the core CMake wiring).
void Addmod_commonScripts()
{
}
