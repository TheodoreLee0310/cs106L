/*
 * 起始模板 1：小游戏（Mini Game）
 *
 * 一个可以用左右方向键控制左右移动的圆形。
 *
 * 你的两个 TODO 任务：
 *   TODO 1：让圆形也能通过上下方向键向上和向下移动。
 *   TODO 2：按下空格键（Space）时让圆形切换为其他颜色。
 *
 * 编译命令（根据你的环境可能需要额外参数，同第 1 步）：
 *   g++ -std=c++20 main.cpp -o main -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Mini Game");
    window.setFramerateLimit(60);

    // “玩家”角色：一个半径为 30 的圆形。
    sf::CircleShape player(30.f);
    player.setFillColor(sf::Color::Cyan);
    player.setPosition({370.f, 270.f});

    // 玩家移动速度，单位为像素/秒。
    const float speed = 300.f;

    // 计时器用于测量帧与帧之间的时间间隔，这样无论电脑运行多快，
    // 玩家的移动速度都保持一致。
    sf::Clock clock;

    bool green = false;

    while (window.isOpen()) {
        // ---- 1. 处理事件 ------------------------------------------------
        // 事件是“单次触发”的操作：例如按下某个键、关闭窗口、点击鼠标等。
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                // `key` 描述了刚刚被按下的键。
                if (key->scancode == sf::Keyboard::Scancode::Escape) {
                    window.close();
                }
                else if (key->scancode == sf::Keyboard::Scancode::Space) {
                    green = !green;
                    player.setFillColor(green ? sf::Color(100, 250, 50) : sf::Color::Cyan);
                }
                // TODO 2：当按下空格键（Space）时，将玩家的填充颜色改为另一种颜色。
                //   完成标准：按下空格键后圆形的颜色明显发生变化。
            }
        }

        // ---- 2. 更新游戏状态 --------------------------------------------
        // `dt` 是距离上一帧经过的秒数（例如 0.016）。
        float dt = clock.restart().asSeconds();

        // isKeyPressed 检查某个键当前是否正处于“按住”状态。
        // 这与上面的 KeyPressed 事件不同，后者只在按键刚被按下时触发一次。
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            player.move({-speed * dt, 0.f});
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            player.move({speed * dt, 0.f});
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)){
            player.move({0.f,-speed * dt});
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)){
            player.move({0.f,speed * dt});
        }
        // TODO 1：按住上方向键时让玩家向上移动，按住下方向键时向下移动。
        // （提示：在 SFML 中 y 轴朝下，因此向上移动对应负的 y 值。）
        //   完成标准：按住上/下方向键时圆形平滑地向上/向下移动。

        // ---- 3. 绘制画面 ------------------------------------------------
        window.clear(sf::Color(30, 30, 40));  // 深蓝灰色背景
        window.draw(player);
        window.display();
    }

    return 0;
}
