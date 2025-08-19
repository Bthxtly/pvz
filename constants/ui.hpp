const int cardHeightSize = 160;
const int cardWidthSize = 128;
const int cardIconHeight = 128;
const int cardLableHeight = cardHeightSize - cardIconHeight;

const int grassSize = 128;

const int cardWidth = 8;
const int cardHeight = 1;
const int grassWidth = 9;
const int grassHeight = 5;

const int cardOriginX = 0;
const int cardOriginY = 0;

const int grassOriginX = 0;
const int grassOriginY = cardHeight * cardHeightSize;

const int mapWidth = grassOriginX + grassWidth * grassSize;
const int mapHeight = grassOriginY + grassHeight * grassSize;

/*
 *  sun     cards    shovel settings
 * +--+--+--+--+--+--+--+--+--+
 * | | | | | | | |󰜐 | |   card
 * +--+--+--+--+--+--+--+--+--+
 * |󰞬 |  |  |  |  |  |  |  |  |
 * |󰞬 |  |  |  |  |  |  |  |  |
 * |󰞬 |󰉊 | |  |  |  |  |󰋦 |  |   grass
 * |󰞬 |  |  |  |  |  |  |  |  |
 * |󰞬 |  |  |  |  |  |  |  |  |
 * +--+--+--+--+--+--+--+--+--+
 *  car
 */
