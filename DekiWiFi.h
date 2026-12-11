#pragma once

#include "IDekiWiFi.h"
#include "DekiWiFiPackage.h"

#include <optional>
#include <span>
#include <string>
#include <vector>

namespace DekiWifi
{

/// Holds the one active WiFi driver.
///
/// Like DekiHttp and DekiGps::DekiGPS: a platform integration package sets
/// its driver with SetCurrent(), and consumers (location providers,
/// provisioning, game code) reach it through GetCurrent().
///
/// One active driver, not a multi-provider registry: a chip has one WiFi
/// radio, and swapping drivers at run time is not a real use. A board with a
/// second radio (an SPI WiFi co-processor) could move this category to the
/// multi-provider pattern without changing consumers' call sites.
class DEKI_WIFI_API DekiWiFi
{
public:
    static void SetCurrent(IDekiWiFi* driver);
    static IDekiWiFi* GetCurrent();
};

/// A network's name and password.
struct Network
{
    std::string ssid;
    std::string password;

    bool operator==(const Network&) const = default;
};

/// The one network a device joins, kept on the device itself (F:/wifi.bin,
/// in its flash) so it joins again after a restart. For a game's own Wi-Fi
/// setup screen: it saves what the user picked and typed, and at the next
/// start connects with it. Nothing of it is in the project or the build.
///
/// The password is kept as it was typed, not encrypted: anyone who can read
/// the device's flash can read it, as with the WiFi settings ESP-IDF keeps.
class DEKI_WIFI_API SavedNetwork
{
public:
    /// The saved network, if there is one.
    static std::optional<Network> Load();

    /// Saves `network` in place of any saved before. False if it could not
    /// be written.
    static bool Save(const Network& network);

    /// Forgets the saved network.
    static bool Forget();

    /// Connects the current driver to the saved network, returning at once
    /// (IDekiWiFi::BeginConnect). False when there is no driver or no saved
    /// network.
    static bool Connect();

    // The file's bytes, for the tests.
    static std::vector<uint8_t> Encode(const Network& network);
    static std::optional<Network> Decode(std::span<const uint8_t> bytes);

    static constexpr const char* kPath = "F:/wifi.bin";
};

}  // namespace DekiWifi
