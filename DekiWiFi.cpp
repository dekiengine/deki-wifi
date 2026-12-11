#include "DekiWiFi.h"

#include <deki/providers/FileSystem.h>

#include <algorithm>
#include <array>

namespace DekiWifi
{

namespace
{
IDekiWiFi* s_Current = nullptr;

// "DKWF", a version byte, then the name and the password, each its length in
// one byte and its bytes. An SSID is at most 32 bytes, a password at most 64.
constexpr std::array<uint8_t, 4> kMagic{ 'D', 'K', 'W', 'F' };
constexpr uint8_t kVersion = 1;
constexpr size_t kMaxSsid = 32;
constexpr size_t kMaxPassword = 64;

Deki::IFileSystem* FileSystemFor(const char* path)
{
    return Deki::FileSystem::IsInitialized() ? Deki::FileSystem::GetFileSystemForPath(path) : nullptr;
}

bool WriteAll(const char* path, std::span<const uint8_t> bytes)
{
    Deki::IFileSystem* fs = FileSystemFor(path);
    Deki::IFileSystem::FileHandle file = fs ? fs->OpenFile(path, Deki::IFileSystem::OpenMode::WriteBinary) : nullptr;
    if (!file)
    {
        return false;
    }
    const bool written = bytes.empty() || fs->WriteFile(file, bytes.data(), bytes.size()) == bytes.size();
    fs->CloseFile(file);
    return written;
}
}

void DekiWiFi::SetCurrent(IDekiWiFi* driver)
{
    s_Current = driver;
}

IDekiWiFi* DekiWiFi::GetCurrent()
{
    return s_Current;
}

std::vector<uint8_t> SavedNetwork::Encode(const Network& network)
{
    const size_t ssid = std::min(network.ssid.size(), kMaxSsid);
    const size_t password = std::min(network.password.size(), kMaxPassword);
    std::vector<uint8_t> bytes(kMagic.begin(), kMagic.end());
    bytes.push_back(kVersion);
    bytes.push_back(static_cast<uint8_t>(ssid));
    bytes.insert(bytes.end(), network.ssid.begin(), network.ssid.begin() + static_cast<std::ptrdiff_t>(ssid));
    bytes.push_back(static_cast<uint8_t>(password));
    bytes.insert(bytes.end(), network.password.begin(),
                 network.password.begin() + static_cast<std::ptrdiff_t>(password));
    return bytes;
}

std::optional<Network> SavedNetwork::Decode(std::span<const uint8_t> bytes)
{
    if (bytes.size() < kMagic.size() + 1 || !std::equal(kMagic.begin(), kMagic.end(), bytes.begin()) ||
        bytes[kMagic.size()] != kVersion)
    {
        return std::nullopt;
    }
    size_t at = kMagic.size() + 1;
    const auto field = [&bytes, &at](size_t most) -> std::optional<std::string>
    {
        if (at >= bytes.size() || bytes[at] > most || bytes.size() - at - 1 < bytes[at])
        {
            return std::nullopt;
        }
        const size_t length = bytes[at];
        std::string value(reinterpret_cast<const char*>(bytes.data() + at + 1), length);
        at += 1 + length;
        return value;
    };
    std::optional<std::string> ssid = field(kMaxSsid);
    std::optional<std::string> password = ssid ? field(kMaxPassword) : std::nullopt;
    if (!password || ssid->empty())
    {
        return std::nullopt;
    }
    return Network{ .ssid = std::move(*ssid), .password = std::move(*password) };
}

std::optional<Network> SavedNetwork::Load()
{
    Deki::IFileSystem* fs = FileSystemFor(kPath);
    if (!fs || !fs->FileExists(kPath))
    {
        return std::nullopt;
    }
    Deki::IFileSystem::FileHandle file = fs->OpenFile(kPath, Deki::IFileSystem::OpenMode::ReadBinary);
    if (!file)
    {
        return std::nullopt;
    }
    std::array<uint8_t, 8 + kMaxSsid + kMaxPassword> buffer{};
    const size_t read = fs->ReadFile(file, buffer.data(), buffer.size());
    fs->CloseFile(file);
    return Decode(std::span(buffer.data(), read));
}

bool SavedNetwork::Save(const Network& network)
{
    return !network.ssid.empty() && WriteAll(kPath, Encode(network));
}

bool SavedNetwork::Forget()
{
    // An empty file: the file systems have no delete, and an empty one reads
    // as no network.
    return WriteAll(kPath, {});
}

bool SavedNetwork::Connect()
{
    IDekiWiFi* wifi = DekiWiFi::GetCurrent();
    const std::optional<Network> network = wifi ? Load() : std::nullopt;
    if (!network)
    {
        return false;
    }
    wifi->BeginConnect(network->ssid.c_str(), network->password.c_str());
    return true;
}

}  // namespace DekiWifi
