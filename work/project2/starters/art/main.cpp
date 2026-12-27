/*
 * 起始模板 2：生成艺术（Generative Art）
 *
 * 绘制一个彩色正方形网格，每个正方形的颜色取决于其所在位置。
 *
 * 你的两个 TODO 任务：
 *   TODO 1：为每个正方形添加边框轮廓。
 *   TODO 2：根据每个正方形所在的列来旋转不同的角度。
 *
 * 编译命令（根据你的环境可能需要额外参数，同第 1 步）：
 *   g++ -std=c++20 main.cpp -o main -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <vector>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Generative Art");
    window.setFramerateLimit(60);

    // 网格大小为 `count` x `count` 个单元格，每个单元格宽 `cellSize` 像素。
    const int count = 10;
    const float cellSize = 80.f;
    const float squareSize = 50.f;

    // 预先一次性创建所有正方形并存入 vector 中。
    std::vector<sf::RectangleShape> squares;
    for (int row = 0; row < count; row++) {
        for (int col = 0; col < count; col++) {
            sf::RectangleShape square({squareSize, squareSize});

            // 将正方形的原点（用于定位和旋转的基准点）从左上角移动到中心。
            square.setOrigin({squareSize / 2.f, squareSize / 2.f});

            // 将正方形放置在对应网格单元格的中心。
            square.setPosition({col * cellSize + cellSize / 2.f, row * cellSize + cellSize / 2.f});

            // 根据正方形的位置选择颜色：向右红色分量递增，向下蓝色分量递增。
            // 每个颜色通道的取值范围为 0-255。
            auto red = static_cast<std::uint8_t>(255 * col / (count - 1));
            auto blue = static_cast<std::uint8_t>(255 * row / (count - 1));
            square.setFillColor(sf::Color(red, 100, blue));

            // TODO 1：为正方形添加几像素宽、与填充色不同的边框轮廓。
            //   完成标准：每个正方形都有清晰可见的轮廓线。

            // TODO 2：根据 `col` 旋转正方形，使越靠右的正方形旋转角度越大。
            // （例如第 0 列不旋转，之后的每一列比前一列多旋转几度。）
            //   完成标准：从左到右，正方形的倾斜角度肉眼可见地逐渐增大。

            squares.push_back(square);
        }
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color::White);
        for (const auto& square : squares) {
            window.draw(square);
        }
        window.display();
    }

    return 0;
}
