#include "words.hpp"
#include <algorithm>
#include <iterator>
#include <string_view>

namespace nautilus {
int language = 0;
namespace {
struct Pair { const char* english; const char* russian; };
constexpr Pair table[]{
    {"Triggerbot", "Триггербот"}, {"KB Redirect", "KB Redirect"}, {"Settings", "Настройки"},
    {"Enable trigger", "Включить триггер"}, {"Trigger while moving", "Триггер в движении"}, {"Click sound", "Звук клика"},
    {"Soft click", "Мягкий клик"}, {"Default", "Обычный"}, {"Cooldown", "Перезарядка"}, {"Sword", "Меч"}, {"Axe", "Топор"}, {"Mace", "Булава"},
    {"Left click duration", "Длительность ЛКМ"}, {"Randomize attack interval", "Разброс интервала атаки"},
    {"Crosshair center", "Центр прицела"}, {"Activation", "Активация"}, {"Reset", "Сброс"}, {"Frame read delay", "Задержка чтения кадра"},
    {"Low", "Низкая"}, {"Medium", "Средняя"}, {"High", "Высокая"}, {"Detection stability", "Стабильность"}, {"Repeat hit delay", "Задержка повтора"},
    {"ms", "мс"}, {"checks", "проверки"}, {"check", "проверка"}, {"cm", "см"}, {"cm/s", "см/с"},
    {"Enable KB Redirect", "Включить KB Redirect"}, {"One hit per press", "Один удар на нажатие"}, {"One hit per trigger", "Один удар на триггер"},
    {"On key press", "По клавише"}, {"With trigger", "С триггером"}, {"Mouse DPI", "DPI мыши"}, {"In-game sensitivity", "Чувствительность в игре"},
    {"Turn speed", "Скорость поворота"}, {"Pause during turn", "Пауза в повороте"}, {"Delay before click", "Задержка перед кликом"},
    {"Turn angle", "Угол поворота"}, {"Random angle", "Случайный угол"}, {"Exact angle", "Точный угол"}, {"Direction", "Направление"},
    {"Left", "Влево"}, {"Right", "Вправо"}, {"Random", "Случайно"}, {"Cursor return accuracy", "Точность возврата"}, {"Return camera", "Возврат камеры"},
    {"Dark", "Тёмная"}, {"Light", "Светлая"}, {"System", "Система"}, {"Hue", "Оттенок"}, {"Saturation", "Насыщенность"},
    {"Interface scale", "Масштаб интерфейса"}, {"HUD scale", "Масштаб HUD"}, {"Font size", "Размер шрифта"}, {"Font weight", "Толщина шрифта"},
    {"Regular", "Обычный"}, {"Medium weight", "Средний"}, {"Interface font", "Шрифт интерфейса"}, {"Tooltips", "Подсказки"},
    {"On hover", "При наведении"}, {"Right click", "Правый клик"}, {"Off", "Выкл."},
    {"Menu shortcut", "Клавиши меню"}, {"Pause shortcut", "Клавиша паузы"}, {"HUD visibility", "Видимость HUD"}, {"Show", "Показать"}, {"Hide", "Скрыть"},
    {"Show HUD in game", "HUD в игре"}, {"Streamer mode", "Режим стримера"}, {"Fullscreen", "Полный экран"},
    {"Show particles", "Показывать частицы"}, {"Blur HUD background", "Размытие фона HUD"}, {"Background dimming", "Затемнение фона"},
    {"Interface language", "Язык интерфейса"}, {"English", "Английский"}, {"Russian", "Русский"}, {"Animation speed", "Скорость анимаций"},
    {"Choose a key", "Выберите клавишу"}, {"Press a key to assign it to this action.", "Нажмите клавишу для этого действия."}, {"Hold", "Удерживать"},
    {"Combine any key with Ctrl, Alt or Shift", "Сочетайте с Ctrl, Alt или Shift"}, {"Defaults", "По умолчанию"}, {"Apply", "Применить"},
    {"Activation keys", "Клавиши активации"}, {"Only trigger while these keys are held.", "Срабатывать, пока эти клавиши зажаты."}, {"Delay after key press", "Задержка после нажатия"},
    {"Press a key", "Нажмите клавишу"}, {"Save settings", "Сохранить настройки"}, {"Load settings", "Загрузить настройки"}, {"Reset settings", "Сбросить настройки"}, {"Close Nautilus", "Закрыть Nautilus"},
    {"Settings saved", "Настройки сохранены"}, {"Settings loaded", "Настройки загружены"}, {"Settings reset", "Настройки сброшены"}, {"No saved settings yet", "Сохранённых настроек пока нет"}, {"Color copied", "Цвет скопирован"},
    {"Sword hit delay", "Удар мечом"}, {"Axe hit delay", "Удар топором"}, {"Mace hit delay", "Удар булавой"}, {"Ready", "Готово"}, {"Turning", "Поворот"}, {"Paused", "Пауза"},
    {"(Exclusive)", "(Режим)"}, {"Fullscreen mode", "Полный экран"}, {"(Movement)", "(Движение)"}, {"(Keybind)", "(Клавиша)"}, {"Music", "Музыка"},
    {"Clicks when the crosshair is on a target. Click the key to change it.", "Кликает, когда прицел на цели. Нажмите на клавишу, чтобы сменить её."},
    {"Works while you walk. The gear chooses the keys.", "Работает на ходу. Шестерёнка выбирает клавиши."},
    {"The time a weapon needs between two full hits.", "Время между двумя полными ударами."},
    {"How long the left button stays down, picked at random between both values.", "Сколько держится левая кнопка: случайно между двумя значениями."},
    {"A random offset for each attack, so no two are alike.", "Случайный сдвиг для каждой атаки."},
    {"The color the crosshair has, and the one it takes on a target. Click a preview to change it.", "Цвет прицела и его цвет на цели. Нажмите на превью, чтобы изменить."},
    {"How long a frame is read before it counts.", "Сколько читается кадр, прежде чем он засчитан."},
    {"How many frames in a row have to agree.", "Сколько кадров подряд должны совпасть."},
    {"Turns the view for one hit and brings it back.", "Поворачивает камеру на один удар и возвращает её."},
    {"From DPI and sensitivity: how far the mouse moves and how long it takes.", "Из DPI и чувствительности: путь мыши и время."},
    {"How close the view comes back to where it was.", "Насколько точно камера возвращается."},
    {"Hides the overlay from recordings. Sample switch without a function here.", "Скрывает оверлей в записи. Здесь переключатель без функции."},
    {"Covers the whole screen: dimming and particles lie behind the menu.", "Занимает весь экран: затемнение и частицы лежат за меню."},
};
} // namespace
const char* L(const char* english) {
    if (language == 0) return english == std::string_view("Medium weight") ? "Medium" : english;
    const auto* at = std::find_if(std::begin(table), std::end(table), [&](const Pair& p) { return p.english == english || std::string_view(p.english) == english; });
    return at == std::end(table) ? english : at->russian;
}
} // namespace nautilus
