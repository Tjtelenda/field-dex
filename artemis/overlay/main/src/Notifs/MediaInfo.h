#ifndef CLOCKSTAR_FIRMWARE_MEDIA_H
#define CLOCKSTAR_FIRMWARE_MEDIA_H

#include <string>
#include <cstdint>

enum class MediaState : uint8_t {
	Stopped,
	Playing,
	Paused
};

struct MediaInfo {
	std::string title;
	std::string artist;
	std::string album;
	std::string appID;
    int volume=-1;
    float duration=0,elapsed=0,rate=0; uint32_t sampled=0;
};

#endif //CLOCKSTAR_FIRMWARE_MEDIA_H