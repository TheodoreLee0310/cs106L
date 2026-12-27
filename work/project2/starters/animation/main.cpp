/*
 * 起始模板 4：动画（Animation）
 *
 * 一个小球在左右两面墙之间来回滑动并反弹。
 *
 * 你的两个 TODO 任务：
 *   TODO 1：让小球同时在垂直方向移动，并在上下两面墙处反弹。
 *   TODO 2：让窗口中央的正方形持续旋转。
 *
 * 编译命令（根据你的环境可能需要额外参数，同第 1 步）：
 *   g++ -std=c++20 main.cpp -o main -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Graphics.hpp>

int main() {
    const float width = 800.f;
    const float height = 600.f;
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Animation");
    window.setFramerateLimit(60);

    // 弹跳的小球。它的原点设在圆心，因此 getPosition() 返回的是小球的中心位置。
    const float radius = 25.f;
    sf::CircleShape ball(radius);
    ball.setFillColor(sf::Color(255, 200, 0));
    ball.setOrigin({radius, radius});
    ball.setPosition({width / 2.f, height / 4.f});

    // 小球的速度，单位为像素/秒。目前它只沿水平方向移动（y 分量为 0）。
    sf::Vector2f velocity(250.f, 0.f);

    // 位于窗口正中央的正方形，原点设在其中心。
    sf::RectangleShape square({80.f, 80.f});
    square.setFillColor(sf::Color(80, 160, 255));
    square.setOrigin({40.f, 40.f});
    square.setPosition({width / 2.f, height / 2.f});

    // 测量帧与帧之间的时间间隔，使运动平滑且速度一致。
    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // 距离上一帧经过的秒数（通常约为 1/60 秒）。
        float dt = clock.restart().asSeconds();

        // 移动小球：位移 = 速度 * 时间。
        ball.move(velocity * dt);

        // 通过反转 x 方向速度实现碰触左右墙壁时的反弹。
        sf::Vector2f pos = ball.getPosition();
        if (pos.x - radius < 0.f && velocity.x < 0.f) {
            velocity.x = -velocity.x;
        }
        if (pos.x + radius > width && velocity.x > 0.f) {
            velocity.x = -velocity.x;
        }

        // TODO 1：给小球一个非零的垂直速度，并让它以与左右墙相同的方式
        // 在上下墙壁处反弹。
        //   完成标准：小球斜向移动并始终保持在窗口内，碰触四面墙都会反弹。

        // TODO 2：让 `square` 在每一帧旋转一点角度，从而持续旋转。
        // 请使用 `dt`，使旋转速度不依赖于帧率。
        //   完成标准：窗口中央的正方形平滑且永不停歇地旋转。

        window.clear(sf::Color(20, 20, 30));
        window.draw(square);
        window.draw(ball);
        window.display();
    }

    return 0;
}
