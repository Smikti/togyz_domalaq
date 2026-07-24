#pragma once

class Indicator {
private:
  uint8_t value;
  bool isReversed;
  bool isTuzdyq;
  bool isActive;
  bool isOneDotted;
  bool isDoubleDotted;

  uint8_t const t = 0b11100001;
  uint8_t const t_reversed = 0b00011101;
  uint8_t const a = 0b00010001;
  uint8_t const a_reversed = 0b10000001;
  uint8_t const j = 0b10001111;
  uint8_t const j_reversed = 0b01110011;
  uint8_t const q = 0b00011001;
  uint8_t const q_reversed = 0b11000001;
  uint8_t const k = 0b01010001;
  uint8_t const k_reversed = 0b10100001;

  uint8_t const ordinarySymbols[10] = { 0b00000011, 0b10011111, 0b00100101, 0b00001101, 0b10011001, 0b01001001, 0b01000001, 0b00011111, 0b00000001, 0b00001001 };
  uint8_t const reversedSymbols[10] = { 0b00000011, 0b11110011, 0b00100101, 0b01100001, 0b11010001, 0b01001001, 0b00001001, 0b11100011, 0b00000001, 0b01000001 };

  uint8_t indicatorSymbol[2] = { 0b0, 0b0 };

  void prepareSymbols() {
    uint8_t displayValue = (value > 99) ? value % 100 : value;  // Убираем сотни, если значение больше 99

    if (isReversed) {
      indicatorSymbol[0] = isTuzdyq ? t_reversed : reversedSymbols[displayValue % 10];
      indicatorSymbol[1] = reversedSymbols[displayValue / 10];
    } else {
      indicatorSymbol[0] = ordinarySymbols[displayValue / 10];
      indicatorSymbol[1] = isTuzdyq ? t : ordinarySymbols[displayValue % 10];
    }
  }

  void prepareBJSymbols() {
    if (value <= 31) {
      if (isReversed) {
        indicatorSymbol[0] = reversedSymbols[value % 10];
        indicatorSymbol[1] = reversedSymbols[value / 10];
      } else {
        indicatorSymbol[0] = ordinarySymbols[value / 10];
        indicatorSymbol[1] = ordinarySymbols[value % 10];
      }
    } else {
      if (isReversed) {
        indicatorSymbol[1] = 0b11111111;
        switch (value) {
          case 'A': indicatorSymbol[0] = a_reversed; break;
          case 'J': indicatorSymbol[0] = j_reversed; break;
          case 'Q': indicatorSymbol[0] = q_reversed; break;
          case 'K': indicatorSymbol[0] = k_reversed; break;
        }
      } else {
        indicatorSymbol[0] = 0b11111111;
        switch (value) {
          case 'A': indicatorSymbol[1] = a; break;
          case 'J': indicatorSymbol[1] = j; break;
          case 'Q': indicatorSymbol[1] = q; break;
          case 'K': indicatorSymbol[1] = k; break;
        }
      }
    }
  }

public:
  // Initialize the indicator
  Indicator()
    : value(0), isReversed(false), isTuzdyq(false), isActive(false), isOneDotted(false), isDoubleDotted(false) {}

  // Update method with isActive flag
  void update(uint8_t _value, bool _isReversed, bool _isTuzdyq, bool _isActive, bool _isOneDotted, bool _isDoubleDotted) {
    value = _value;
    isReversed = _isReversed;
    isTuzdyq = _isTuzdyq;
    isActive = _isActive;
    isOneDotted = _isOneDotted;
    isDoubleDotted = _isDoubleDotted;

    if (GAMEMODE == bj)
      prepareBJSymbols();
    else
      prepareSymbols();  // only prepare data if active
  }

  uint8_t* getIndicatorSymbol() {
    return indicatorSymbol;
  }

  bool getIsActive() {
    return isActive;
  }

  bool getIsReversed() {
    return isReversed;
  }

  bool getIsOneDotted() {
    return isOneDotted;
  }

  bool getIsDoubleDotted() {
    return isDoubleDotted;
  }

  bool isThreeDigits() {
    return value > 99;
  }
};
