//
// Created by Miroslav Aktuganov on 16.04.2026.
//

#define STB_IMAGE_IMPLEMENTATION
#include "../../Utils/stb_image.h"

#include "View/ArcanoidView.h"

int main()
{
    const auto ball = Ball({ 0.0, 0.0 }, 1.0);
    const auto racket = Racket({ 0.0, 0.0 }, 4.0, 0.6);

    auto model = ArcanoidModel(
        3,
        ball,
        racket,
        3,
        12,
        {2.0, 2.0},
        30.0,
        30.0,
        0.5
    );
    auto viewModel = ArcanoidViewModel(std::make_shared<ArcanoidModel>(model));
    auto view = ArcanoidView(viewModel);

    view.Run();

    return 0;
}

// заменить текстуру Тинькова на нормальную
// поправить вращение шара
// поменять логику отражения шара
// поменять halfFieldWidth и halfFieldHeight на нормальную системную координат в Model
// переименовать Cube в Brick
// сделать скругления у Brick для лучшего расчета коллизии между шаром и Brick

// сделать бонусы более узнаваемыми (жизнь – сердечко, пушка – автоматы)