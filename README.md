# mod-common

Header-only shared code for the AzerothCore **branding module family**
(`mod-branding`, `mod-branded-bots`, `mod-branded-mercenary`).

It is the single source of truth for the small vocabulary those modules used to copy-paste between
each other: the brand taxonomy and the injected-dependency interfaces the pure cores are written
against. Consolidating them here means there is one enum to extend and one interface to implement,
and it lets each consumer declare the dependency explicitly so it survives **dynamic** linkage.

## What lives here

All under `src/branding/common/` (dependency-free C++20 -- no AzerothCore headers):

| Header    | Provides                                                        |
|-----------|----------------------------------------------------------------|
| `Brand.h` | `Branding::BrandId`, `Branding::ActivitySource`, `Branding::RoleContribution` |
| `Rng.h`   | `Branding::IRng` -- injected randomness (determinism)          |
| `Clock.h` | `Branding::IClock` -- injected time source (determinism)       |

### Namespace

The shared symbols keep the historical **`Branding`** namespace. This was a deliberate choice to
minimise churn: every existing consumer already refers to `Branding::BrandId` / `Branding::IRng`
(directly, or via aliases such as `using MercBrandId = Branding::BrandId;`), so moving the
definitions here required **no** source changes to those references. Read `Branding` as "the shared
brand vocabulary", not "the mod-branding module".

### Include convention

Consumers include the headers with the `branding/common/` prefix:

```cpp
#include "branding/common/Brand.h"
```

Only the `src/` root is exposed as an include directory. Bare names (`#include "Brand.h"`) are
intentionally **not** supported so a consumer's own `Rng.h` / `Clock.h` / `Config.h` can never be
shadowed by these shared headers.

## Consuming it (CMake)

`mod-common` is exposed as a header-only `INTERFACE` library. The AzerothCore core repo defines the
`mod-common` target in `modules/CMakeLists.txt` before the per-module `.cmake` hooks run; a consumer
links it from its own `<module>.cmake`:

```cmake
if(TARGET mod-common)
    GetProjectNameOfModuleName("${SOURCE_MODULE}" _project)
    if(TARGET ${_project})          # dynamic linkage: module has its own target
        target_link_libraries(${_project} PUBLIC mod-common)
    endif()
endif()
```

Under **static** linkage every module is compiled into the aggregate `modules` target, which the
core wiring links to `mod-common` once, so statically-linked consumers pick the headers up too.
Because the target is `INTERFACE` (headers only) it contributes include paths and no objects, so
static builds are unaffected.

## Layout

```
mod-common/
├── mod-common.cmake              # defensive INTERFACE-target declaration (see file header)
├── src/
│   ├── mod_common_loader.{h,cpp} # no-op loader so it fits the module contract
│   └── branding/common/*.h       # the shared headers
└── tests/standalone/             # fast, self-contained GoogleTest build
```

## Tests

```bash
cmake -S tests/standalone -B build/standalone
cmake --build build/standalone
ctest --test-dir build/standalone --output-on-failure
```
