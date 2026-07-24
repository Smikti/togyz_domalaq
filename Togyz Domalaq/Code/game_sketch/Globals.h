#pragma once

enum GameMode {  // вид игры
  tq,                      // Тогызкумалак
  bs,                      // Бестемше
  ts,                      // Тасьянс
  bj
};

enum Result {  // результат игры
  undefined,             // еще не определен
  push,                  // ничья
  win0side,              // выиграл 1 игрок
  win1side               // выиграл 2 игрок
};

enum Opponent  {  // оппонент
  human,                   // чел
  botOppo                  // бот
};

enum AnimationMode {
  animationOff,
  animationOn
};

enum Premove {
  premoveOff,
  premoveOn
};

extern GameMode LASTGAMESTATUS;
extern GameMode GAMEMODE;
extern Opponent OPPONENT;
extern Result RESULT;
extern AnimationMode ANIMATIONMODE;
extern Premove PREMOVE;