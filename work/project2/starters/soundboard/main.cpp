/*
 * 起始模板 5：音板（Soundboard）
 *
 * 按下 A、S 或 D 键播放一个音符。每个音符在屏幕上都有一个彩色按键垫，
 * 在播放声音时会高亮显示。
 *
 * 这些音符由程序自身生成（见下方的 `makeTone`），因此不需要外部音频文件。
 * 如果你愿意，也可以改为加载 .wav 或 .ogg 文件——请参阅 SFML 音频教程。
 *
 * 你的两个 TODO 任务：
 *   TODO 1：添加第四个音符，在按下 F 键时播放。
 *   TODO 2：使用上下方向键调高或调低所有音符的音量。
 *
 * 编译命令（注意额外添加了 -lsfml-audio；根据你的环境可能需要额外参数，同第 1 步）：
 *   g++ -std=c++20 main.cpp -o main -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdint>
#include <vector>

/*
 * 生成一个包含 0.5 秒指定频率（单位 Hz）纯音的 sf::SoundBuffer。
 * 你不需要修改或深入理解此函数就能完成 TODO，但基本原理如下：
 * 声音是由一系列“采样点”（范围在 -32768 到 32767 之间的数值）组成的列表，
 * 描述了扬声器随时间振动的方式。每秒重复 `frequency` 次的正弦波
 * 听起来就像一个乐音。
 */
sf::SoundBuffer makeTone(float frequency) {
    const unsigned int sampleRate = 44100;  // 每秒采样数
    const float duration = 0.5f;            // 持续时间（秒）
    const auto sampleCount = static_cast<std::size_t>(sampleRate * duration);
    const float pi = 3.14159265f;

    std::vector<std::int16_t> samples(sampleCount);
    for (std::size_t i = 0; i < sampleCount; i++) {
        float t = static_cast<float>(i) / sampleRate;
        float fade = 1.f - static_cast<float>(i) / sampleCount;  // 渐弱淡出，避免结尾出现“咔哒”杂音
        samples[i] = static_cast<std::int16_t>(12000 * fade * std::sin(2 * pi * frequency * t));
    }

    return sf::SoundBuffer(samples.data(), samples.size(), 1, sampleRate, {sf::SoundChannel::Mono});
}

/* 在指定的 x 坐标处创建一个彩色正方形“按键垫”。 */
sf::RectangleShape makePad(float x, sf::Color color) {
    sf::RectangleShape pad({150.f, 150.f});
    pad.setPosition({x, 175.f});
    pad.setFillColor(color);
    return pad;
}

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 500}), "Soundboard");
    window.setFramerateLimit(60);

    // sf::SoundBuffer 保存音频数据，sf::Sound 负责播放该缓冲区。
    // （只要对应的 sf::Sound 仍在使用，缓冲区就必须保持存活。）
    sf::SoundBuffer bufferC = makeTone(261.63f);  // 音符 C
    sf::SoundBuffer bufferE = makeTone(329.63f);  // 音符 E
    sf::SoundBuffer bufferG = makeTone(392.00f);  // 音符 G

    sf::Sound soundC(bufferC);
    sf::Sound soundE(bufferE);
    sf::Sound soundG(bufferG);

    // 每个音符对应一个按键垫，方便直观看到哪个音符正在播放。
    sf::RectangleShape padC = makePad(25.f, sf::Color(230, 80, 80));
    sf::RectangleShape padE = makePad(225.f, sf::Color(80, 200, 120));
    sf::RectangleShape padG = makePad(425.f, sf::Color(80, 140, 230));

    // TODO 1（a 部分）：创建第四个音符。使用 makeTone 创建一个新的缓冲区
    // （可以试试 440.0 Hz，即音符 A）以及一个新的 sf::Sound 来播放它。
    // 在 x = 625 处加第四个按键垫是可选的，但加上效果更好。

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->scancode == sf::Keyboard::Scancode::A) {
                    soundC.play();
                } else if (key->scancode == sf::Keyboard::Scancode::S) {
                    soundE.play();
                } else if (key->scancode == sf::Keyboard::Scancode::D) {
                    soundG.play();
                }

                // TODO 1（b 部分）：当按下 F 键时播放你的新音符。
                //   完成标准：按下 F 键会播放一个之前没听过的新音符。

                // TODO 2：按下上方向键时提高所有音符的音量；按下下方向键时
                // 降低所有音符的音量。（音量范围是 0 到 100，初始值为 100，
                // 所以你可能需要先调低音量，再测试调高效果。）
                //   完成标准：按几次下方向键后音符明显变轻，按上方向键后又变响。
            }
        }

        // 声音正在播放时按键垫高亮显示，其余时间变暗（半透明）。
        auto drawPad = [&window](sf::RectangleShape& pad, const sf::Sound& sound) {
            sf::Color color = pad.getFillColor();
            color.a = (sound.getStatus() == sf::Sound::Status::Playing) ? 255 : 70;
            pad.setFillColor(color);
            window.draw(pad);
        };

        window.clear(sf::Color(25, 25, 25));
        drawPad(padC, soundC);
        drawPad(padE, soundE);
        drawPad(padG, soundG);
        window.display();
    }

    return 0;
}
