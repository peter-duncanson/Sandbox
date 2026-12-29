#include <raylib.h>

typedef enum {
    EAST = 1,
    WEST = -1
} SpriteDir;

typedef struct {
    Texture2D texture;
    Rectangle dest_rect;
    Vector2 vel;
    SpriteDir dir;
} Sprite;

