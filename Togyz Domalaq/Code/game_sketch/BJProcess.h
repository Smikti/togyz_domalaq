#include "Globals.h"
#include "BJ.h"
#include "Platform.h"

class BJProcess {
private:
  Platform &platform;
  BJ *game = nullptr;
  uint8_t forPlayer;
  unsigned long gameEndTime = 0;
  uint8_t enoughButton;
  uint8_t anotherButton;

public:
  BJProcess(Platform &p)
    : platform(p) {
  }
  ~BJProcess() {
    delete game;
  }

  uint8_t loop() {
    if (!game) return 0;

    // --- 1. Добор второй карты дилеру, если есть блэкджек
    bool playerBJ = game->getSide(forPlayer).isBlackjack();
    bool dealerBJ = game->getSide(1 - forPlayer).isBlackjack();

    if (playerBJ && game->getSide(1 - forPlayer).getCardCount() == 1) {
      game->dealCard(1 - forPlayer); // Добираем вторую карту дилеру
      game->startDealerDraw();
      platform.updateBJIndicators(*game, forPlayer);
      platform.displayOnLed();
      return 0;
    }

    // --- 2. Если игра завершена, ждём 2 секунды и перезапускаем
    if (RESULT != undefined) {
      if (millis() - gameEndTime >= 2000) {
        game->restartGame();
        RESULT = undefined;
        gameEndTime = 0;
      }

      platform.updateBJIndicators(*game, forPlayer);
      platform.displayOnLed();
      return 0;
    }

    // --- 3. Добор дилера
    if (game->isDealerDrawing()) {
      if (game->dealerStep()) {
        BJSide &player = game->getSide(forPlayer);
        BJSide &dealer = game->getSide(1 - forPlayer);

        uint8_t playerSum = player.getSum();
        uint8_t dealerSum = dealer.getSum();

        bool playerBust = playerSum > 21;
        bool dealerBust = dealerSum > 21;

        bool playerBJ = player.isBlackjack();
        bool dealerBJ = dealer.isBlackjack();

        // --- Определение результата (универсально)
        if (playerBust && dealerBust)
          RESULT = push;
        else if (playerBust)
          RESULT = (1 - forPlayer == 0) ? win0side : win1side;
        else if (dealerBust)
          RESULT = (forPlayer == 0) ? win0side : win1side;
        else if (playerBJ && !dealerBJ)
          RESULT = (forPlayer == 0) ? win0side : win1side;
        else if (!playerBJ && dealerBJ)
          RESULT = (1 - forPlayer == 0) ? win0side : win1side;
        else if (playerSum > dealerSum)
          RESULT = (forPlayer == 0) ? win0side : win1side;
        else if (dealerSum > playerSum)
          RESULT = (1 - forPlayer == 0) ? win0side : win1side;
        else
          RESULT = push;

        gameEndTime = millis();  // начинаем таймер завершения
      }

      platform.updateBJIndicators(*game, forPlayer);
      platform.displayOnLed();
      return 0;
    }

    // --- 4. Ход игрока
    uint8_t pressedButton = platform.getPressedButton();

    if (pressedButton == anotherButton) {
      game->dealCard(forPlayer);
      if (game->getSide(forPlayer).getSum() >= 21) {
        game->startDealerDraw();  // сразу запускаем добор
      }
    }

    if (pressedButton == enoughButton) {
      game->startDealerDraw();
    }

    platform.updateBJIndicators(*game, forPlayer);
    platform.displayOnLed();

    return pressedButton;
  }

  void init(uint8_t _forPlayer) {
    delete game;
    game = nullptr;

    RESULT = undefined;
    forPlayer = _forPlayer;
    gameEndTime = 0;

    if (forPlayer == 0) {
      anotherButton = 1;
      enoughButton = 2;
    } else {
      anotherButton = 10;
      enoughButton = 11;
    }

    game = new BJ(forPlayer);
    platform.updateBJIndicators(*game, forPlayer);
  }
};
