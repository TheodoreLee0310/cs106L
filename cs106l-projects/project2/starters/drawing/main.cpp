/*
 * 起始模板 3：绘图程序（Drawing Program）
 *
 * 在窗口任意位置点击鼠标左键即可在该处印出一个圆形。
 *
 * 你的两个 TODO 任务：
 *   TODO 1：点击鼠标右键时，在点击位置印出一个正方形。
 *   TODO 2：按下 C 键时清空画布。
 *
 * 编译命令（根据你的环境可能需要额外参数，同第 1 步）：
 *   g++ -std=c++20 main.cpp -o main -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Graphics.hpp>
#include <vector>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Drawing Program");
    window.setFramerateLimit(60);

    // 存储用户目前绘制的所有图形。
    std::vector<sf::CircleShape> circles;
    std::vector<sf::RectangleShape> squares;

    const float radius = 20.f;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                // `click->position` 是鼠标相对窗口左上角的像素坐标。
                // 它的类型是 sf::Vector2i（整数），因此这里转换为
                // sf::Vector2f（浮点数）以便定位图形。
                sf::Vector2f where(click->position);

                if (click->button == sf::Mouse::Button::Left) {
                    sf::CircleShape circle(radius);
                    circle.setFillColor(sf::Color(255, 120, 80));
                    // 让圆形以点击位置为中心，而不是把左上角放在点击处。
                    circle.setOrigin({radius, radius});
                    circle.setPosition(where);
                    circles.push_back(circle);
                }

                // TODO 1：如果按下的是鼠标右键，创建一个 sf::RectangleShape 正方形，
                // 以 `where` 为中心定位，并将其添加到 `squares` 向量中。（下方代码已负责绘制它。）
                //   完成标准：右键点击会在光标中心处印出一个正方形。
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->scancode == sf::Keyboard::Scancode::Escape) {
                    window.close();
                }

                // TODO 2：如果按下了 C 键，清除所有已绘制的图形。
                //   完成标准：按下 C 键后窗口变空白，且之后可以继续重新绘制。
            }
        }

        window.clear(sf::Color(245, 240, 230));  // 米白色“画纸”背景
        for (const auto& circle : circles) {
            window.draw(circle);
        }
        for (const auto& square : squares) {
            window.draw(square);
        }
        window.display();
    }

    return 0;
}
