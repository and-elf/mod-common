#ifndef MOD_COMMON_LOADER_H
#define MOD_COMMON_LOADER_H

// Entrypoint the AzerothCore module loader calls (Add<dir-with-underscores>Scripts). mod-common is a
// header-only shared library and registers no scripts, so this is intentionally a no-op; it exists
// only so the module satisfies the loader contract in both static and dynamic linkage.
void Addmod_commonScripts();

#endif // MOD_COMMON_LOADER_H
