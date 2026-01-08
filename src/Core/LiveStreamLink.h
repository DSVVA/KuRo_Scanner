#pragma once

#include <string>
#include <map>

enum class LiveStreamStatus : uint8_t
{
    Normal = 0,
    Absent = 1,
    NotLive = 2,
    Error = 3
};

class LiveBili
{
public:
    LiveBili(const std::string& roomID);
    LiveStreamStatus GetLiveStreamStatus();
    std::string GetLiveStreamLink();

private:
    std::string GetLinkByRealRoomID(const std::string& realRoomID);
    std::string GetStreamUrl(const std::string& url, const std::map<std::string, std::string>& param);
    std::string m_roomID;
    std::string m_realRoomID;
};

class LiveDouyin
{
public:
    LiveDouyin(const std::string& roomID);
    LiveStreamStatus GetLiveStreamStatus();
    std::string GetLiveStreamLink() const;
    ~LiveDouyin();

private:
    std::string m_roomID;
    std::string m_flvUrl;
};