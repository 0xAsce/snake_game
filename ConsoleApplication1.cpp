#include "raylib.h"
#include <iostream>
#include <vector>
#include <deque>
#include <raymath.h>
#include <iostream>
using namespace std;

Color green = { 173, 204, 96,255 };
Color red = { 255, 0, 0, 255 };
Color darkgreen = { 43, 51,24, 255 };
Color colo1 = green;
int cellsize = 30;
int cellcount = 25; 
double lastupdate = 0;
double speed = 0.1;
int score = 0;
int offset = 75;

Vector2 UP = { 0, -1 };
Vector2 DOWN = { 0, 1 };
Vector2 LEFT = { -1, 0 };
Vector2 RIGHT = { 1, 0 };



bool eventtriggered(double interval) {
	double currenttime = GetTime(); //0.4
	if (currenttime - lastupdate >= interval) {
		lastupdate = currenttime;
		return true;
	}
	else {
		return false;
	}
}
bool elementindeque(Vector2 element, deque <Vector2> deque) {
	for (unsigned int i = 0; i < deque.size(); i++) {
		if (Vector2Equals(deque[i], element)) {
			return true;
		}
	}
	return false;
}

class Snake {
public:
	Texture2D texture;
	Texture2D texturehead;
	deque<Vector2> body = { Vector2{6,9},Vector2{5,9},Vector2{4,9} };
	Vector2 direction = { 1,0 };
	bool addsegment = false;
	Snake() {
		Image image = LoadImage("Graphics/snakebody.png");
		ImageResize(&image, cellsize, cellsize );   // width, height
		texture = LoadTextureFromImage(image);
		UnloadImage(image);
		choseimage();

	}
	void choseimage() {
		if (direction == UP) {
			Image imagehead = LoadImage("Graphics/snakeheadup.png");
			ImageResize(&imagehead, cellsize, cellsize);   // width, height
			texturehead = LoadTextureFromImage(imagehead);
			UnloadImage(imagehead);
		}
		if (direction == DOWN) {
			Image imagehead = LoadImage("Graphics/snakeheaddown.png");
			ImageResize(&imagehead, cellsize, cellsize);   // width, height
			texturehead = LoadTextureFromImage(imagehead);
			UnloadImage(imagehead);
		}
		if (direction == LEFT) {
			Image imagehead = LoadImage("Graphics/snakeheadleft.png");
			ImageResize(&imagehead, cellsize, cellsize);   // width, height
			texturehead = LoadTextureFromImage(imagehead);
			UnloadImage(imagehead);
		}
		if (direction == RIGHT) {
			Image imagehead = LoadImage("Graphics/snakeheadright.png");
			ImageResize(&imagehead, cellsize, cellsize);   // width, height
			texturehead = LoadTextureFromImage(imagehead);
			UnloadImage(imagehead);
		}
	}

	void Draw() {
		for (unsigned int i = 0; i < body.size(); i++) {
			float x = body[i].x;
			float y = body[i].y;
			Rectangle segment = Rectangle(offset + x * cellsize, offset + y * cellsize, (float)cellsize, (float)cellsize);
			DrawRectangleRounded(segment, 0.5, 6, darkgreen);
			/*for (unsigned int i = 1; i < body.size(); i++) {
				DrawTexture(texturehead, body[0].x * cellsize, body[0].y * cellsize, WHITE);
				DrawTexture(texture, body[i].x * cellsize, body[i].y * cellsize, WHITE);
			}*/
		}
	}
	~Snake() {
		UnloadTexture(texture);
		UnloadTexture(texturehead);
	}
	void Update() {
		body.push_front(Vector2Add(body[0], direction));
		if (addsegment == true) {
			addsegment = false;
		}
		else {
			body.pop_back();
		}
	}
	void Reset() {
		body = { Vector2{6,9},Vector2{5,9},Vector2{4,9} };
		direction = { 1,0 };
	}
};

class Food {

public:
	Vector2 position;
	Texture2D texture;

	Food(deque <Vector2> snakebody) {
		generatefood();
		position = generaterandompos(snakebody);
	}
	void generatefood() {
		const char* foods[] = {
		"Graphics/apple.png",
		"Graphics/banana.png",
		"Graphics/tomato.png",
		"Graphics/grape.png",
		"Graphics/rasberry.png"
		};

		int index = GetRandomValue(0, 4);
		if (texture.id != 0) {
			UnloadTexture(texture);
		}
		Image image = LoadImage(foods[index]);
		ImageResize(&image, 32, 32);
		texture = LoadTextureFromImage(image);
		UnloadImage(image);
	}
	~Food() {
		UnloadTexture(texture);
	}
	void Draw() {
		DrawTexture(texture, offset + position.x * cellsize,offset + position.y * cellsize, WHITE);
	}
	Vector2 generaterandomcell() {
		float x = GetRandomValue(0, cellcount - 1);
		float y = GetRandomValue(0, cellcount - 1);
		return Vector2(x,y);
	}
	Vector2 generaterandompos(deque<Vector2> snakebody) {
		generatefood();
		Vector2 position = generaterandomcell();
		while (elementindeque(position, snakebody)) {
			position = generaterandomcell();
		}
		return position;
	}
};

class Game {
public:
	Snake snake = Snake();
	Food food = Food(snake.body);
	Sound eatsound;
	Sound wallsound;
	bool running = true;
	
	Game() {
		InitAudioDevice();
		eatsound = LoadSound("Sounds/eat.mp3");
		wallsound = LoadSound("Sounds/wall.mp3");
	}
	~Game() {
		UnloadSound(eatsound);
		UnloadSound(wallsound);
		CloseAudioDevice();
	}
	void Draw() {
		food.Draw();
		snake.Draw();
	 }
	void Update() {
		if (running) {
			snake.Update();
			CheckForCollision();
			checkcollisionwithedges();
		}
	}
	void CheckForCollision() {
		if (Vector2Equals(snake.body[0], food.position)) {
			food.position = food.generaterandompos(snake.body);
			snake.addsegment = true;
			score = score + 1;
			PlaySound(eatsound);
		}
	}
	void checkcollisionwithedges() {
		if (snake.body[0].x == cellcount || snake.body[0].x == -1) {
			GameOver();
		}
		if (snake.body[0].y == cellcount || snake.body[0].y == -1) {
			GameOver();
		}
		for (unsigned int i = 3; i < snake.body.size(); i++) {
			if (snake.body[0] == snake.body[i] && snake.body.size() > 4) {
				GameOver();
			}
		}
	}
	void GameOver() {
		snake.Reset();
		score = 0;
		running = false;
		colo1 = red;
		PlaySound(wallsound);
	}
};

int main() {
	InitWindow(2*offset + cellsize*cellcount, 2*offset + cellsize*cellcount, "snake game");
	SetTargetFPS(100);

	Game game = Game();
	while (WindowShouldClose() == false) {
		BeginDrawing();
		DrawText(TextFormat("your score: %d", score), 20, 20, 40, red);
		if (eventtriggered(speed)) {
			game.Update();
		}
		if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1) {
			game.snake.direction = UP;
			colo1 = green;
			game.running = true;
		}
		if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1) {
			game.snake.direction = DOWN;
			colo1 = green;
			game.running = true;
		}
		if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1) {
			game.snake.direction = LEFT;
			colo1 = green;
			game.running = true;
		}
		if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1) {
			game.snake.direction = RIGHT;
			colo1 = green;
			game.running = true;
		}
		if (IsKeyDown(KEY_SPACE)) {
			speed = 0.05;
		}else {
			speed = 0.1;
		}

		ClearBackground(colo1);
		DrawRectangleLinesEx(Rectangle{ (float)offset - 5,(float)offset - 5,(float)cellsize * cellcount + 10,(float)cellsize * cellcount + 10 }, 5, darkgreen);
		game.Draw();
		EndDrawing();
	}
	
	CloseWindow();
	return 0;
}