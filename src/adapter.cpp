#include <iostream>
#include <string>
#include <memory>
#include <vector>

/**
 * @brief 1. Target (目标接口)
 * 这是客户端代码期望使用的统一接口。
 */
class IMediaPlayer {
public:
    virtual ~IMediaPlayer() = default;
    virtual void play(const std::string& filename) = 0;
};

/**
 * @brief (一个符合目标接口的已有类)
 * 这是一个现代的视频播放器，它直接实现了目标接口。
 */
class ModernVideoPlayer : public IMediaPlayer {
public:
    void play(const std::string& filename) override {
        std::cout << "ModernVideoPlayer: Playing video file '" << filename << "'" << std::endl;
    }
};

/**
 * @brief 2. Adaptee (被适配者)
 * 这是一个遗留的音频播放器，它的接口与我们的新系统不兼容。
 * 注意它的方法名是 playLegacyAudio，而不是 play。
 */
class LegacyAudioPlayer {
public:
    void playLegacyAudio(const std::string& audioFile) {
        std::cout << "LegacyAudioPlayer: Playing audio '" << audioFile << "' using old API." << std::endl;
    }
};

/**
 * @brief 3. Adapter (适配器)
 * 适配器实现了目标接口 IMediaPlayer，并在内部包装了一个 LegacyAudioPlayer 对象。
 * 它将对 play() 方法的调用转换为对 LegacyAudioPlayer 的 playLegacyAudio() 方法的调用。
 */
class AudioPlayerAdapter : public IMediaPlayer {
private:
    std::unique_ptr<LegacyAudioPlayer> legacyPlayer;

public:
    AudioPlayerAdapter() : legacyPlayer(std::make_unique<LegacyAudioPlayer>()) {}

    void play(const std::string& filename) override {
        std::cout << "Adapter: Converting call for '" << filename << "'..." << std::endl;
        legacyPlayer->playLegacyAudio(filename);
    }
};

// 4. Client (客户端)
int main() {
    std::vector<std::unique_ptr<IMediaPlayer>> players;
    players.push_back(std::make_unique<ModernVideoPlayer>());
    players.push_back(std::make_unique<AudioPlayerAdapter>());

    std::cout << "--- Client: Iterating through all media players ---" << std::endl;
    for (const auto& player : players) {
        player->play("some_file.dat");
    }

    return 0;
}
