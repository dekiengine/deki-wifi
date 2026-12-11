# Changelog

Notable changes to `deki-wifi`. Engine and editor changes are in the
[engine changelog](https://github.com/dekiengine/deki-engine/blob/master/CHANGELOG.md).

A package's `minEngine` names the engine version it needs. Before 1.0 a
breaking change bumps the minor across the editor, the engine and every
package together, so a package with no changes of its own is still released
alongside one that has them.

## Unreleased

### Added
- **Joins without waiting** (`BeginConnect`, `GetStatus`): the game asks to
  join and goes on drawing. `GetStatus` says Connecting or Connected, or why
  it could not join: `WrongPassword`, `NotFound` or `Failed`. A connection
  that drops is joined again for as long as it is wanted.
- **Searches without waiting** (`BeginScan`, `IsScanning`, `GetScanResults`).
  Each network found says whether it needs a password (`DekiAP::secured`).
- **Sets the clock from the internet** (`StartTimeSync`, `IsTimeSynced`), from
  the time server named, once WiFi is on.
- **Remembers the network** (`SavedNetwork`): `Save`, `Load`, `Forget` and
  `Connect`. Kept in the board's flash (`F:/wifi.bin`), never in the project.

### Changed
- `IDekiWiFi` has the calls above as pure virtuals: a driver of your own
  needs them.
- Code moved off C idioms, with no change in behaviour: `()` in place of
  `(void)` in parameter lists.

## 0.50.0

### Added
- **Says what a device needs** (`deviceNeeds`: `wifi`): a game that uses
  this package is listed in the Deki store as needing Wi-Fi.

## 0.40.0

### Changed
- `minEngine` 0.40.0: built against engine 0.40.0. A build of this package
  from before does not load and is rebuilt.

## 0.22.0

### Changed
- `minEngine` 0.22.0: built against engine 0.22.0. A build of this package
  from before does not load and is rebuilt.

## 0.19.0

### Changed
- `minEngine` 0.19.0: built against engine 0.19.0, whose component metadata records the package each class is in. A build of this package from before does not load and is rebuilt.

## 0.18.0

### Changed
- `minEngine` 0.18.0. Reflection ABI 21: the package must be rebuilt.
- **Names follow the code style** (deki-engine/docs/codestyle): types, functions and enum values are PascalCase, constants kPascalCase, members m_PascalCase, locals and parameters camelCase. The code is formatted with clang-format 22.
- The functions the editor finds by name are PascalCase: DekiWiFiRegisterComponents, DekiWiFiGetAutoComponentCount, DekiWiFiEnsureRegistered and the rest. Built against engine ABI 21; a build of this package from before does not load and is rebuilt.

## 0.17.0

### Changed
- `minEngine` 0.17.0. Reflection ABI 20: the package must be rebuilt.

## 0.16.0

### Changed
- **Moved into the `DekiWifi` namespace.** Every component was declared at global
  scope, which made its identity a bare class name — the name a scene file
  stores and the name the registry keys on — so two packages defining one name
  collided there with nothing to tell them apart. Each component carries
  `DEKI_FORMER_NAME` with the name it was saved under before, so existing
  scenes load unchanged and are written back qualified on the next save.
  Code naming these types needs the namespace: `using namespace DekiWifi;` or a
  qualified name.
- Enum properties are stored by name rather than by number, so appending to an
  enum or reordering one no longer changes what a saved scene means. Files
  written before this still read.
- `minEngine` 0.16.0. Reflection ABI 17: the package must be rebuilt.

## 0.15.0

### Changed
- No changes of its own. Released alongside engine 0.15.0 so `minEngine`
  tracks the engine version.
