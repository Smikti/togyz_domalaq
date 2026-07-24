#define DATA_595 2              // DS
#define LATCH_595 3             // ST_CP
#define CLOCK_595 4             // SH_CP
#define CLOCK_ENABLE_PIN_165 5  // CE
#define CLOCK_165 6             // CP
#define LOAD_165 7              // PL
#define DATA_165 8              // Q7
#define BTN17 9                 // 17-button
#define BTN18 10                // 18-button

void setup() {
  Serial.begin(9600);  // Инициализация UART для отладки

  // Настройка контактов для работы с регистрами сдвига
  pinMode(CLOCK_595, OUTPUT);
  pinMode(DATA_595, OUTPUT);
  pinMode(LATCH_595, OUTPUT);
  digitalWrite(LATCH_595, HIGH);  // Отключаем LATCH

  // Настройка контактов для работы с кнопками
  pinMode(LOAD_165, OUTPUT);
  pinMode(CLOCK_ENABLE_PIN_165, OUTPUT);
  pinMode(CLOCK_165, OUTPUT);
  pinMode(DATA_165, INPUT);

  // Настройка кнопок
  pinMode(BTN17, INPUT);
  pinMode(BTN18, INPUT);
}

uint8_t dataForShift[6] = { 0b0, 0b11111111, 0b11111111, 0b11111111, 0b11111111, 0b11111111 };
uint8_t const ordinarySymbols[10] = { 0b00000011, 0b10011111, 0b00100101, 0b00001101, 0b10011001, 0b01001001, 0b01000001, 0b00011111, 0b00000001, 0b00001001 };
uint8_t const reversedSymbols[10] = { 0b00000011, 0b11110011, 0b00100101, 0b01100001, 0b11010001, 0b01001001, 0b00001001, 0b11100011, 0b00000001, 0b01000001 };

void prepareDataForShift(int pressedButton) {
  for (int i = 1; i < 6; i++) {
    dataForShift[i] = 0b11111111;
  }

  switch (pressedButton) {
    case 1:
      dataForShift[1] = 0b00111111;
      return;
    case 2:
      dataForShift[1] = 0b11001111;
      return;
    case 3:
      dataForShift[1] = 0b11110011;
      return;
    case 4:
      dataForShift[1] = 0b11111100;
      return;
    case 5:
      dataForShift[2] = 0b00111111;
      return;
    case 6:
      dataForShift[2] = 0b11001111;
      return;
    case 7:
      dataForShift[2] = 0b11110011;
      return;
    case 8:
      dataForShift[2] = 0b11111100;
      return;
    case 9:
      dataForShift[3] = 0b00111111;
      return;
    case 10:
      dataForShift[3] = 0b11110011;
      return;
    case 11:
      dataForShift[3] = 0b11111100;
      return;
    case 12:
      dataForShift[4] = 0b00111111;
      return;
    case 13:
      dataForShift[4] = 0b11001111;
      return;
    case 14:
      dataForShift[4] = 0b11110011;
      return;
    case 15:
      dataForShift[4] = 0b11111100;
      return;
    case 16:
      dataForShift[5] = 0b00111111;
      return;
    case 17:
      dataForShift[5] = 0b11001111;
      return;
    case 18:
      dataForShift[5] = 0b11110011;
      return;
  }
}

void displayCheck() {
  digitalWrite(LATCH_595, LOW);  // Разрешить запись
  for (int i = 5; i >= 0; i--) {
    shiftOut(DATA_595, CLOCK_595, LSBFIRST, dataForShift[i]);
  }
  digitalWrite(LATCH_595, HIGH);  // Сохранить результат
}

void getButton() {
  uint8_t incoming[2] = { 0b0, 0b0 };
  int pressedButton = 0;
  uint8_t buttonAddress[16][2] = {
    { 0b00000001, 0b00000000 },  // 1
    { 0b00000010, 0b00000000 },  // 2 nqfh --
    { 0b00000100, 0b00000000 },  // 3 bot
    { 0b00001000, 0b00000000 },  // 4 nqnh
    { 0b00010000, 0b00000000 },  // 5 reset
    { 0b00100000, 0b00000000 },  // 6 fqfh
    { 0b01000000, 0b00000000 },  // 7 human
    { 0b10000000, 0b00000000 },  // 8
    { 0b00000000, 0b00000001 },  // 9
    { 0b00000000, 0b00000010 },  // 10
    { 0b00000000, 0b00000100 },  // 11 nqfh --
    { 0b00000000, 0b00001000 },  // 12 bot
    { 0b00000000, 0b00010000 },  // 13 nqnh
    { 0b00000000, 0b00100000 },  // 14 reset
    { 0b00000000, 0b01000000 },  // 15 fqfh
    { 0b00000000, 0b10000000 }   // 16 human
  };

  // Активируем регистры для считывания
  digitalWrite(LOAD_165, HIGH);
  digitalWrite(CLOCK_165, HIGH);
  digitalWrite(CLOCK_ENABLE_PIN_165, LOW);

  // Считывание данных с регистра сдвига
  for (int i = 0; i < 2; i++) {
    incoming[i] = shiftIn(DATA_165, CLOCK_165, MSBFIRST);
  }

  // Завершаем считывание
  digitalWrite(CLOCK_ENABLE_PIN_165, HIGH);
  digitalWrite(LOAD_165, LOW);

  // Проверка нажатой кнопки среди 16 входов
  for (int i = 0; i < 16; i++) {
    if (buttonAddress[i][0] == incoming[0] && buttonAddress[i][1] == incoming[1]) {
      pressedButton = i + 1;
      break;
    }
  }

  // Проверка дополнительных кнопок
  if (digitalRead(BTN17) == HIGH) {
    pressedButton = 17;
  }
  if (digitalRead(BTN18) == HIGH) {
    pressedButton = 18;
  }

  prepareDataForShift(pressedButton);
}

void loop() {
  displayCheck();
  getButton();
}
