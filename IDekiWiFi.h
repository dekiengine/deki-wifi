#pragma once

#include <deki/providers/IPackage.h>
#include <cstdint>
#include <cstddef>

namespace DekiWifi
{

/// One nearby WiFi access point, as ScanAPs reports it.
struct DekiAP
{
    uint8_t bssid[6] = { 0, 0, 0, 0, 0, 0 };
    char ssid[33] = { 0 };  // null-terminated, up to 32 bytes per spec
    int8_t rssi = 0;        // dBm
    uint8_t channel = 0;
    // it asks for a password
    bool secured = false;
};

/// Where a connection started with BeginConnect has got to.
enum class WiFiStatus : uint8_t
{
    // not connected, and not trying to
    Off,
    // trying, or trying again after the network dropped
    Connecting,
    // associated, with an IP
    Connected,
    // the network turned the password down; it stopped trying
    WrongPassword,
    // no network by that name in range; it stopped trying
    NotFound,
    // anything else that stopped it; GetLastError says what
    Failed,
};

/// A WiFi radio.
///
/// Hardware only: connect, disconnect, status, scan, and the network time
/// once connected. It has no provisioning UI; SavedNetwork (DekiWiFi.h)
/// keeps one network's name and password on the device for the game's own
/// setup screen. A connection that drops is tried again until Disconnect.
///
/// Each call comes in two kinds: Connect and ScanAPs block until they are
/// done, for a boot helper or a tool; BeginConnect and BeginScan return at
/// once and are followed from a game's Update, so the screen keeps moving.
///
/// The platform integration package loaded at run time implements it and
/// registers its driver with DekiWiFi::SetCurrent() at package load. One
/// active driver: a chip has one radio.
class IDekiWiFi : public Deki::IPackage
{
public:
    const char* GetPackageCategory() const override { return "wifi"; }

    /// Connects to the access point, blocking up to timeoutMs. Returns true
    /// if it associated and got an IP within the timeout. On failure the
    /// implementation logs the reason and IsConnected() returns false.
    /// Calling Connect again with new credentials replaces the previous
    /// attempt.
    virtual bool Connect(const char* ssid, const char* password, uint32_t timeoutMs) = 0;

    /// Disconnects from the current AP. Safe to call when not connected.
    virtual void Disconnect() = 0;

    /// True when the station is associated and has an IP.
    virtual bool IsConnected() const = 0;

    /// Actively scans for nearby APs, blocking while it scans (usually ~2 s).
    /// Writes up to maxCount entries into `out` and returns how many, or a
    /// negative value on a driver error. Works while connected, though some
    /// chips briefly drop the connection.
    virtual int ScanAPs(DekiAP* out, int maxCount) = 0;

    /// Starts connecting and returns at once; GetStatus follows it. A first
    /// attempt that the network turns down ends in WrongPassword or
    /// NotFound; once connected, a dropped connection is tried again.
    virtual void BeginConnect(const char* ssid, const char* password) = 0;

    /// Where the last BeginConnect or Connect has got to.
    virtual WiFiStatus GetStatus() const = 0;

    /// Starts a scan and returns at once (it takes about 2.5 s). False when
    /// one cannot start now, such as while a connection is being made.
    virtual bool BeginScan() = 0;

    /// True from BeginScan until its results are in.
    virtual bool IsScanning() const = 0;

    /// The last scan's access points, strongest first: up to maxCount of
    /// them written to `out`, and how many.
    virtual int GetScanResults(DekiAP* out, int maxCount) = 0;

    /// Keeps the device's clock (std::time, std::chrono::system_clock) set
    /// from a network time server, such as "pool.ntp.org", from the next
    /// connection on. Returns at once.
    virtual void StartTimeSync(const char* server) = 0;

    /// True once the clock has been set from the network time server.
    virtual bool IsTimeSynced() const = 0;

    /// Tears down the WiFi stack; a later Connect starts it again. For power
    /// saving or going offline on purpose.
    virtual void Shutdown() = 0;
};

}  // namespace DekiWifi
