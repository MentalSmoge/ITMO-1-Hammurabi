#include "Game.h"
#include <iostream>
#include "CityStats.h"
#include "Input.h"
#include <fstream>
#include <filesystem>

struct Game::inputChanges {
    int wheatNew;
    int acreNew;
    int wheatToEat;
    int acreToPlant;
};
void Game::run() {
    std::cout << "Добро пожаловать в игру!" << std::endl;
    city.generateAcrePrice();
    if (loadIfExists()) {
        CityStats new_city;
        if (load(new_city)) {
            std::cout << "Сохранение успешно загружено!\n";
            city = new_city;
        }
        else {
            std::cout << "Ошибка загрузки сохранения.\n";
        }
    }
    while (is_running) {
        render();
        saveAndExitInput();
        Game::inputChanges newChanges = input();
        update(newChanges);
    }
    render();
    if (city.round < 10 || failed) {
        std::cout << "Слишком много население умерло от голода. Вы проиграли.\n";
    }
    else {
        double P = 100.0 * city.total_died / city.total_population;
        double L = double(city.acre) / city.population;

        std::cout << "===== Итоги вашего правления =====\n";
        std::cout << "Среднегодовой процент умерших от голода: " << P << "%\n";
        std::cout << "Акров земли на одного жителя: " << L << "\n";

        if (P > 33 && L < 7)
            std::cout << "Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас их города. Теперь вы вынуждены влачить жалкое существование в изгнании.\n";
        else if (P > 10 && L < 9)
            std::cout << "Вы правили железной рукой, подобно Нерону и Ивану Грозному. Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем\n";
        else if (P > 3 && L < 10)
            std::cout << "Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, но многие хотели бы увидеть вас во главе города снова\n";
        else
            std::cout << "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше\n";
        
    }
}

void Game::update(Game::inputChanges newChanges) {
    RNGInRound round;
    city.wheat = newChanges.wheatNew;
    city.total_population += city.population;
    city.wheat_per_acre = round.wheat_from_acre;
    city.wheat_gained = newChanges.acreToPlant * city.wheat_per_acre;
    city.wheat += city.wheat_gained;
    city.wheat_rat_eaten = city.wheat * round.wheat_rat_eaten / 100;
    city.wheat -= city.wheat_rat_eaten;
    int canFeed = newChanges.wheatToEat / city.person_eat_wheat;
    city.population_just_died = std::max(0, city.population - canFeed);
    
    if (city.population_just_died > city.population * 45 / 100)
    {
        is_running = false;
        failed = true;
    }
    
    city.population -= city.population_just_died;

    int population_just_gained = city.population_just_died / 2 + (5 - city.wheat_per_acre) * city.wheat / 600 + 1;
    if (population_just_gained < 0) population_just_gained = 0;
    if (population_just_gained > 50) population_just_gained = 50;
    city.population_just_gained = population_just_gained;
    city.population += population_just_gained;

    city.acre = newChanges.acreNew;
    city.plague = round.plague;
    if (city.plague) {
        city.population = floor(city.population / 2);
    }
    city.total_died += city.population_just_died;
    city.round++;
    if (city.round > 10) {
        is_running = false;
    }
    city.generateAcrePrice();

}

void Game::render() {
    std::cout << "___________________\n";
    std::cout << city.getStats();
}

void Game::saveAndExitInput() {
    std::cout << "Выйти из игры? (Y/N) (Прогресс будет сохранен)\n";
    std::string input;
    std::cout << "> ";
    std::getline(std::cin, input);
    if (input == "y" || input == "Y") {
        save(city);
        is_running = false;
        exit(0);
    }
}

Game::inputChanges Game::input() {
    while (true) {

        int newWheat = city.wheat;
        int newAcre = city.acre;

        int maxBuy = city.wheat / city.acre_price;

        int acresToBuy = Input::number(
            "Сколько акров купить?",
            0,
            maxBuy
        );

        newAcre += acresToBuy;
        newWheat -= acresToBuy * city.acre_price;

        int acresToSell = Input::number(
            "Сколько акров продать?",
            0,
            newAcre
        );

        newAcre -= acresToSell;
        newWheat += acresToSell * city.acre_price;

        int wheatToEat = Input::number(
            "Сколько пшеницы отдать на пропитание?",
            0,
            newWheat
        );
        newWheat -= wheatToEat;
        int maxPlant = std::min(newAcre, city.population * 10);
        maxPlant = std::min(maxPlant, int(newWheat*0.5));
        int acresToPlant = Input::number(
            "Сколько акров засеять?",
            0,
            maxPlant
        );
        newWheat -= int(acresToPlant * 0.5);
        std::cout << "___________________\n";
        if (Input::confirm("Отдать приказы? (Y/N): ")) {
            Game::inputChanges changes = { newWheat, newAcre, wheatToEat, acresToPlant };
            return changes;
        }
        render();
    }
}

void Game::save(CityStats city) {
    std::ofstream out("save.txt");
    if (!out) {
        std::cout << "Ошибка сохранения\n";
        return;
    }
    out << city.getSaveStats();
}

bool Game::load(CityStats& city) {

    std::ifstream in("save.txt");
    if (!in) {
        std::cerr << "Не удалось открыть файл сохранения.\n";
        return false;
    }
    std::string line1, line2, line3, line4, line5, line6, line7;
    if (!std::getline(in, line1) ||
        !std::getline(in, line2) ||
        !std::getline(in, line3) ||
        !std::getline(in, line4) ||
        !std::getline(in, line5) ||
        !std::getline(in, line6) ||
        !std::getline(in, line7))
    {
        std::cerr << "Неправильный файл сохранения.\n";
        return false;
    }

    try {
        city.round = std::stoi(line1);
        city.population = std::stoi(line2);
        city.wheat = std::stoi(line3);
        city.acre = std::stoi(line4);
        city.acre_price = std::stoi(line5);
        city.total_died = std::stoi(line6);
        city.total_population = std::stoi(line7);
    }
    catch (...) {
        std::cerr << "Файл сохранения повреждён (некорректные данные).\n";
        return false;
    }
    return true;
}

bool Game::loadIfExists() {
    if (std::filesystem::exists("save.txt")) 
        return Input::confirm("Найден файл сохранения. Загрузить его? (Y/N): ");

    return false;
}
