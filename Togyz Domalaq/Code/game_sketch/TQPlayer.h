class TQPlayer {
public:
  uint8_t* holes;         // Лунки с кумалами
  bool* tuz;              // Массив значений туздыков
  uint8_t caldron = 0;    // Казан
  uint8_t numberOfHoles;  // Количество лунок

  // Конструктор, который выделяет память для лунок и туздыков
  TQPlayer(uint8_t numberOfHoles) {
    this->numberOfHoles = numberOfHoles;
    holes = new uint8_t[numberOfHoles]();  // Динамическое выделение памяти для лунок
    tuz = new bool[numberOfHoles]();       // Динамическое выделение памяти для туздыков
  }

  // Деструктор для освобождения выделенной памяти
  ~TQPlayer() {
    delete[] holes;  // Освобождаем память для лунок
    delete[] tuz;    // Освобождаем память для туздыков
  }

  // Проверка, есть ли туздык у игрока
  bool hasTuz() {
    for (uint8_t i = 0; i < numberOfHoles; i++) if (tuz[i]) return true;
    return false;
  }

  // Проверка на "Атсырау" (если у одного игрока все лунки пустые)
  bool isAtsyrauing() {
    for (uint8_t i = 0; i < numberOfHoles; i++) if (holes[i] != 0) return false;
    return true;
  }
};
