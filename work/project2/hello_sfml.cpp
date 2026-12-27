/*
 * hello_sfml.cpp
 *
 * 第 1 步检查点：如果该程序能成功编译、打开窗口并显示一个绿色圆形，
 * 说明你的 SFML 环境配置正常。
 *
 * 示例编译命令（根据你的环境可能需要额外参数）：
 *   g++ -std=c++20 hello_sfml.cpp -o hello_sfml -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Graphics.hpp>
#include <iostream>

// 第 2 步的起始代码是为 SFML 3 编写的。如果这一行编译失败，
// 说明你安装的是 SFML 2，需要先进行升级。
static_assert(SFML_VERSION_MAJOR >= 3, "This project requires SFML 3.x");

int main() {
    std::cout << "Hello from SFML " << SFML_VERSION_MAJOR << "." << SFML_VERSION_MINOR << "."
              << SFML_VERSION_PATCH << "!" << std::endl;

    // 打开一个 800x600 带标题的窗口。
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Hello, SFML!");
    window.setFramerateLimit(60);

    // 一个半径为 100 像素、填充为绿色的圆形。
    sf::CircleShape circle(100.f);
    circle.setFillColor(sf::Color::Green);
    circle.setPosition({300.f, 200.f});

    // 主循环：每帧运行一次，直到窗口关闭。
    while (window.isOpen()) {
        // 处理自上一帧以来的所有事件（按键、鼠标点击等）。
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // 每一帧：清空屏幕，绘制所有对象，然后显示出来。
        window.clear();
        window.draw(circle);
        window.display();
    }

    return 0;
}
