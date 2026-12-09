# Toolbox

Personal, cross-project CMake and C++ toolbox. It collects the project-setup
patterns and header-only utilities that otherwise get re-derived from scratch
in every new project — currently backing a lattice Boltzmann solver and a
Bayesian model-based clustering project.

This is not a general-purpose library aimed at external users: no API
stability guarantees, no roadmap. It grows on demand, driven by whatever the
current downstream project needs. Tagged releases are the only thing meant
to be pinned against; `main` can change shape at any time.

## Layout

- **`bootstrap/`** — PowerShell scripts (and the templates they use) to
  scaffold a brand-new CPM-based project from an empty folder: fetch CPM
  itself, optionally wire up Toolbox as a dependency, and generate a starting
  `CMakeLists.txt` / `CMakePresets.json`. See each script's own parameters.
- **`cmake/`** — reusable CMake modules, meant to be `include()`-d by any
  project that depends on Toolbox via CPM:
  - `CommonSettings.cmake` — project-wide setup (`toolbox_setup_project`).
  - `CompilerFlags.cmake` — per-compiler warning/optimization flags.
  - `Parallelism.cmake` — OpenMP detection and linking
    (`toolbox_link_parallelism`).
  - `Dependencies.cmake` (+ `dependencies/`) — CPM-based fetching of
    third-party dependencies (Catch2, Google Benchmark, ...).
  - `ExecutablesUtilities.cmake` — helpers for declaring executables/tests.
  - `SubdirectoriesUtilities.cmake` — helpers for opting subdirectories
    in/out of the build.
  - `Utilities.cmake` — misc helpers, including `toolbox_add_interface_library`
    / `toolbox_add_project_library` for declaring a header-only library and
    optionally linking it against Toolbox.
  - `bootstrap/CpmSourceCache.cmake` — the one piece of bootstrap that has
    to be vendored verbatim into any consuming project, since it runs before
    Toolbox itself is fetchable.
  - `presets/shared.json` — shared `CMakePresets.json` fragment, included by
    downstream projects.
- **`cmake-tbx/`** — Toolbox's own test-only dependencies/setup; irrelevant
  to consumers.
- **`include/tbx/`** — the header-only C++ library, organized by topic
  rather than listed file-by-file (expect this to grow as new topics get
  extracted from downstream projects): generic linear algebra (`linalg/`),
  console and file I/O (`io/`), reusable concepts (`concepts/`), small
  numeric helpers (`math/`), OpenMP pragma helpers (`parallel/`),
  filesystem/process helpers (`fs/`, `process/`), and so on. Browse the
  headers directly for what's actually available — this list is
  deliberately not kept in sync header-by-header.
- **`test/`** — Catch2 test suite for `include/tbx`.

## Using the C++ library in another project

```cmake
CPMAddPackage(
    NAME Toolbox
    GIT_REPOSITORY https://github.com/Dany02sw/Toolbox.git
    GIT_TAG v0.4.2
)
list(APPEND CMAKE_MODULE_PATH "${Toolbox_SOURCE_DIR}/cmake")

include(Utilities)
target_link_libraries(my_target PRIVATE toolbox)
```

Requires C++23 and CMake ≥ 3.25.

## Scaffolding a new project

From an empty project directory (after copying in, or cloning, this repo's
`bootstrap/` folder):

```powershell
./bootstrap-new-project.ps1 -ProjectName Mbc -ToolboxTag v0.4.2
```

This fetches CPM, generates a root `CMakeLists.txt` wired to Toolbox at the
given tag, and syncs the shared CMake presets. Pass `-WithToolbox:$false` to
scaffold CPM/CMake only, without the Toolbox dependency.

## License

MIT (see `LICENSE`).