#pragma once
class BJSide {
private:
  uint8_t hand[12];

  uint8_t computeCardValue(uint8_t c) const {
    if (c >= 2 && c <= 10) return c;
    if (c == 'J' || c == 'Q' || c == 'K') return 10;
    if (c == 'A') return 11;
    return 0;
  }

public:
  bool isBlackjack() const {
    return getCardCount() == 2 && getSum() == 21;
  }

  void resetCards() {
    for (uint8_t i = 0; i < 12; i++) {
      hand[i] = 0;
    }
  }

  void addCard(uint8_t c) {
    for (uint8_t i = 0; i < 12; i++) {
      if (hand[i] == 0) {
        hand[i] = c;
        break;
      }
    }
  }

  void getHand(uint8_t out[9]) const {
    // Считаем ненулевые карты
    uint8_t count = 0;
    for (uint8_t i = 0; i < 12; i++) {
      if (hand[i] != 0) count++;
    }

    if (count <= 9) {
      // Просто копируем до 9 элементов
      for (uint8_t i = 0; i < 9; i++) {
        out[i] = (i < count) ? hand[i] : 0;
      }
      return;
    }

    // Если больше 9, делаем разбиение по чанкам по 9
    uint8_t chunkCount = (count - 1) / 9;  // сколько полных чанков по 9 (кроме последней карты)
    uint8_t lastIndex = count - 1;         // последняя карта

    // Заполняем все чанки суммами
    for (uint8_t chunk = 0; chunk < chunkCount; chunk++) {
      uint8_t sum = 0;
      uint8_t ace_count = 0;
      for (uint8_t i = chunk * 9; i < (chunk + 1) * 9; i++) {
        uint8_t v = hand[i];
        if (v == 0) continue;
        if (v == 'A') {
          sum += 11;
          ace_count++;
        } else {
          sum += computeCardValue(v);
        }
      }
      // Коррекция тузов
      while (sum > 21 && ace_count > 0) {
        sum -= 10;
        ace_count--;
      }
      out[chunk] = sum;
    }

    // Последний элемент массива = последняя карта
    out[chunkCount] = hand[lastIndex];

    // Остальные ячейки обнуляем
    for (uint8_t i = chunkCount + 1; i < 9; i++) {
      out[i] = 0;
    }
  }

  bool hasAce() const {
    for (uint8_t i = 0; i < 12; i++) {
      if (hand[i] == 'A') return true;
    }
    return false;
  }

  uint8_t getSum() const {
    uint8_t sum = 0;
    uint8_t ace_count = 0;
    for (uint8_t i = 0; i < 12; i++) {
      if (hand[i] == 0) continue;
      if (hand[i] >= 2 && hand[i] <= 10) sum += hand[i];
      else if (hand[i] == 'J' || hand[i] == 'Q' || hand[i] == 'K') sum += 10;
      else if (hand[i] == 'A') {
        sum += 11;
        ace_count++;
      }
    }
    while (sum > 21 && ace_count > 0) {
      sum -= 10;
      ace_count--;
    }
    return sum;
  }

  uint8_t getSumAce1() const {
    uint8_t sum = 0;
    for (uint8_t i = 0; i < 12; i++) {
      if (hand[i] == 0) continue;
      if (hand[i] >= 2 && hand[i] <= 10) sum += hand[i];
      else if (hand[i] == 'J' || hand[i] == 'Q' || hand[i] == 'K') sum += 10;
      else if (hand[i] == 'A') sum += 1;
    }
    return sum;
  }

  bool isSoft() const {
    uint8_t sum = 0;
    uint8_t ace_count = 0;
    for (uint8_t i = 0; i < 12; i++) {
      if (hand[i] == 0) continue;
      if (hand[i] == 'A') {
        sum += 11;
        ace_count++;
      } else if (hand[i] >= 2 && hand[i] <= 10) {
        sum += hand[i];
      } else {
        sum += 10;
      }
    }
    return (ace_count > 0 && sum <= 21);
  }

  uint8_t getCardCount() const {
    uint8_t count = 0;
    for (uint8_t i = 0; i < 12; i++) {
      if (hand[i] != 0) count++;
    }
    return count;
  }
};
