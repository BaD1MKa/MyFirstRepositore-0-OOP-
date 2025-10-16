
/*
Завдання 
1.Добавити колізію метеоритів куль та корабля
2.Добавити Рахунок
3.Добавити стартове та цінцеве меню гри
4.Добавити список лідерів
*/




#include <iostream>
#include <vector>
#include <algorithm>
#include <conio.h>
#include <windows.h>
#include <random>
#include <ctime>
using namespace std;
bool gameRunning = true;						//Чи гра запущена
const size_t ELEMS = 2;							//Кількість елеменітв(0 - ROWS, 1-COLS) для динамічних масивів що зберігають координати
size_t countTimeBrakeFoSpawnMeteor = 0;			//Використовуєтсья функцією для сповільненя спавну великих метеоритів
size_t countTimeBrakeFoMoveMeteor = 0;			//Використовуєтсья функцією для сповільненя руху великих метеоритів
size_t countBigMeteors = 0;						//Кількість великих метеоритів
int** BigMeteorPos = nullptr;					//Координати метеорита
const size_t BigMeteorX = 3;					//Висота метеорита
const size_t BigMeteorY = 4;					//Ширина метеорита
const char bigMeteorite[BigMeteorX][BigMeteorY]	//Сам великий метеорит
					{{" _ "},
					 {"( )"},
					 {" - "}};
int SCORE = 0;
const size_t ROWS = 25;							// Розмір поля
const size_t COLS = 40;							// Ширина поля
char Playingfield[ROWS][COLS];					// Саме поле
size_t shipPos_x = ROWS - 2;					//Стартова позиція корабля в рядках
size_t shipPos_y = COLS / 2;					//Стартова позиція корабля в колоні
const size_t SpaceshipROWS = 3;					//Висота корабля
const size_t SpaceshipCOLS = 8;					// Ширина корабля
const char Spaceship[SpaceshipROWS][SpaceshipCOLS]	// Сам корабель
					{{"  /^\\  "},
					{ "<^-|-^>"},
					{ " ^^ ^^ "}};
size_t countTimeBrakeFoSpawnBullet = 0;			//Використовуєтсья функцією для сповільненя спавну куль
size_t countBullet = 0;							//Кількість куль(Використовується в BulletPos як розмір миссива) 
int** BulletPos = nullptr;						//Позиція куль
const char Bullet = 'o';						// Сама куля
void SetCursorPosition(int x, int y)			//Встановлення курсора(для очиски екрана)
{
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void ClearScreen()								//Очистка екрана
{
	SetCursorPosition(0, 0);
}
void FillPlayingfield()							//Замальовка самого поля
{
	for (size_t i = 0; i < ROWS; i++) 
	{
		for (size_t j = 0; j < COLS; j++)
		{
			j == 0 ? Playingfield[i][j] = '*' : j == COLS - 1 ? Playingfield[i][j] = '*' : Playingfield[i][j] = ' ';
		}
	}
	
	
}

void MoveShipInPlayingfield(const size_t Pos_y)//Замальовка літака в поле
{
	FillPlayingfield();
	for (size_t i = ROWS - 1, x = SpaceshipROWS - 1; i >= ROWS - SpaceshipROWS; i--, x--)
	{
		for (size_t j = (Pos_y - SpaceshipCOLS / 2) + 1, y = 0; j < Pos_y + SpaceshipCOLS / 2; j++, y++)
		{
			Playingfield[i][j] = Spaceship[x][y];
		}
	}
}

void PrintPlayingfield()										//Вивід ігрового поля
{
	for (size_t i = 0; i < ROWS; i++)
	{
		for (size_t j = 0; j < COLS; j++)
		{
			cout << Playingfield[i][j];
		}
		cout << endl;
	}
	cout << "----------------------------------------" << endl;
	cout << "SCORE: " << SCORE << " | METEORS: " << countBigMeteors << " | BULLETS: " << countBullet << rand()%2<<endl;
	cout << "----------------------------------------" << endl;
}
void DeleteElement(size_t index_to_delete, int**& ArrayPos, size_t& countArray)
{
	// 1. Перевірка на неможливі індекси та порожній масив
	if (countArray == 0 || index_to_delete >= countArray) {
		return;
	}

	// 2. Обробка крайнього випадку: видалення останнього елемента
	if (countArray == 1) {
		delete[] ArrayPos[0]; // Звільняємо вміст останнього елемента
		delete[] ArrayPos;    // Звільняємо масив покажчиків
		ArrayPos = nullptr;   // Встановлюємо в nullptr для безпеки
		countArray = 0;
		return;
	}

	// 3. Створюємо новий масив покажчиків (на 1 менше)
	int** newArrayPos = new int* [countArray - 1];

	// 4. Копіювання елементів зі зсувом
	for (size_t i = 0; i < countArray; i++)
	{
		if (i < index_to_delete) {
			// Елементи до видаленого копіюються без зсуву
			newArrayPos[i] = ArrayPos[i];
		}
		else if (i > index_to_delete) {
			// Елементи після видаленого копіюються зі зсувом на -1
			newArrayPos[i - 1] = ArrayPos[i];
		}
	}

	// 5. КРИТИЧНО: Звільнення пам'яті вмісту елемента, який видаляється
	delete[] ArrayPos[index_to_delete];

	// 6. Звільнення старого масиву покажчиків
	delete[] ArrayPos;

	// 7. Оновлення покажчика та лічильника
	ArrayPos = newArrayPos;
	countArray--;
}
void DeleteBullet(size_t OverFieldPos) 
{
	if (countBullet == 1) {
		delete[] BulletPos[0]; 
		delete[] BulletPos;    
		BulletPos = nullptr;   
		countBullet = 0;
		return;
	}
	int** newBulletPos = new int* [countBullet - 1];

	for (size_t i = 0; i < countBullet; i++)
	{
		if (i < OverFieldPos) {
			// Елементи до видаленого копіюються без зсуву
			newBulletPos[i] = BulletPos[i];
		}
		else if (i > OverFieldPos) {
			// Елементи після видаленого копіюються зі зсувом на -1
			newBulletPos[i - 1] = BulletPos[i];
		}
	}
	delete[]BulletPos[OverFieldPos];
	delete[]BulletPos;
	BulletPos = newBulletPos;
	countBullet--;

}

void MoveBullet()												//логіка руху кулі
{
	
	for (int i = 0; i < countBullet; i++)
	{
		if (BulletPos[i][0] - 1 < 0)
		{
			DeleteElement(i, BulletPos, countBullet);
			i--;
			continue;
		}
		else
		{
			BulletPos[i][0]--;
		}
	}
	
}


void SpawnShipBullet(size_t y_pos)								//Спавн вистрілів
{
	countTimeBrakeFoSpawnBullet++;
	if (countTimeBrakeFoSpawnBullet > 10) {

		int** newBulletPos = new int* [countBullet + 1];

		for (size_t i = 0; i < countBullet; i++)
		{
			newBulletPos[i] = BulletPos[i];
		}
		newBulletPos[countBullet] = new int[ELEMS];
		newBulletPos[countBullet][0] = ROWS - 4;
		newBulletPos[countBullet][1] = y_pos;
		delete[]BulletPos;
		BulletPos = newBulletPos;
		countBullet++;
		countTimeBrakeFoSpawnBullet = 0;
	}
}

void DrawBullets()   //Функція з ШІ для малювання
{
	for (size_t i = 0; i < countBullet; ++i) {
		size_t row = BulletPos[i][0];
		size_t col = BulletPos[i][1];

		// Перевіряємо межі (хоча MoveBullet вже обробляє вихід за межі) 
		if (row < ROWS && col > 0 && col < COLS - 1) {
			Playingfield[row][col] = Bullet;
		}
	}
}
void DrawBigMeteor()
{
	for (size_t i = 0; i < countBigMeteors; i++)
	{
		size_t meteor_start_row = BigMeteorPos[i][0];
		size_t meteor_start_col = BigMeteorPos[i][1];

		for (size_t j = 0; j < BigMeteorX; j++)
		{
			size_t map_row = meteor_start_row + j;

			// Якщо рядок виходить за межі поля, пропускаємо
			if (map_row >= ROWS) continue;

			for (size_t k = 0; k < BigMeteorY - 1; k++)
			{
				char meteor_char = bigMeteorite[j][k];
				size_t map_col = meteor_start_col + k;

				// 1. Ігноруємо пробіли
				if (meteor_char == ' ') continue;

				// 2. Ключова перевірка: Не малювати на рамках (map_col = 0, map_col = COLS - 1)
				// та не виходити за межі ігрового простору.
				if (map_col <= 0 || map_col >= COLS - 1 || map_row <= 0 || map_row >= ROWS - 1) continue;

				Playingfield[map_row][map_col] = meteor_char;
			}
		}
	}
}
void MoveBigMeteor() {
	countTimeBrakeFoMoveMeteor++;
	if (countTimeBrakeFoMoveMeteor > 3) {
		for (int i = 0; i < countBigMeteors; i++) {

			// 1. ПЕРЕВІРКА ВИХОДУ ЗА МЕЖІ ПОЛЯ (ВЕРТИКАЛЬ)
			if (BigMeteorPos[i][0] + BigMeteorX >= ROWS) { // Виправлено: ROWS+1 -> ROWS
				DeleteElement(i, BigMeteorPos, countBigMeteors);
				i--;
				continue;
			}
			else {
				// 2. ВЕРТИКАЛЬНИЙ РУХ (ЗАВЖДИ ВНИЗ)
				BigMeteorPos[i][0]++;

				// 3. ГОРИЗОНТАЛЬНИЙ РУХ ТА ВІДБИТТЯ

				// Рухається ВПРАВО (BigMeteorPos[i][2] == 0)
				if (BigMeteorPos[i][2] == 0) {

					// Якщо правий край метеорита ДОТОРКНУВСЯ до правої рамки (COLS - 1)
					if (BigMeteorPos[i][1] + BigMeteorY >= COLS - 1) {
						// Змінюємо напрямок на ЛІВО
						BigMeteorPos[i][2] = 1; // ✅ ВИПРАВЛЕНО: присвоєння
						BigMeteorPos[i][1]--;   // Одразу робимо крок назад
					}
					else
					{
						// Рухаємося вправо
						BigMeteorPos[i][1]++;
					}
				}
				// Рухається ВЛІВО (BigMeteorPos[i][2] == 1)
				else // (BigMeteorPos[i][2] == 1)
				{
					// Якщо лівий край метеорита ДОТОРКНУВСЯ до лівої рамки (col 0)
					if (BigMeteorPos[i][1] <= 1) { // 1 - це перша вільна колонка
						// Змінюємо напрямок на ПРАВО
						BigMeteorPos[i][2] = 0; // ✅ ВИПРАВЛЕНО: присвоєння
						BigMeteorPos[i][1]++;   // Одразу робимо крок вперед
					}
					else
					{
						// Рухаємося вліво
						BigMeteorPos[i][1]--;
					}
				}
			}
		}
		countTimeBrakeFoMoveMeteor = 0;
	}
}
void SpawnMeteor() 
{
	countTimeBrakeFoSpawnMeteor++;
	if (countTimeBrakeFoSpawnMeteor > 29) {
		int** newBigMeteorPos = new int* [countBigMeteors + 1];

		for (size_t i = 0; i < countBigMeteors; i++)
		{
			
			newBigMeteorPos[i] = BigMeteorPos[i];
		}

		newBigMeteorPos[countBigMeteors] = new int[ELEMS+1]; // Костиль для метеоритів, якщо 3 елекмент == 0 то вправо якщо 1 то вліво
		newBigMeteorPos[countBigMeteors][0] = 0;
		newBigMeteorPos[countBigMeteors][1] = (rand() % (COLS - BigMeteorY - 2)) + 1;
		newBigMeteorPos[countBigMeteors][2] = rand()%2;
		delete[]BigMeteorPos;
		BigMeteorPos = newBigMeteorPos;
		countBigMeteors++;
		countTimeBrakeFoSpawnMeteor = 0;
	}
}

bool isShot(size_t i, size_t j) {
	size_t meteor_row = BigMeteorPos[i][0];
	size_t meteor_col = BigMeteorPos[i][1];
	size_t bullet_row = BulletPos[j][0];
	size_t bullet_col = BulletPos[j][1];
	// Куля (1x1) влучає в обмежувальну рамку метеорита (BigMeteorX x BigMeteorY)
	// Додаємо +1 до зони зіткнення, щоб уникнути "проскоків"
	if (bullet_row >= meteor_row &&
		bullet_row < meteor_row + BigMeteorX &&
		bullet_col >= meteor_col &&
		bullet_col < meteor_col + BigMeteorY)
	{
		return true;
	}
	return false;
}

bool CheckShipCollision(size_t y_pos) {
	// РОЗМІРИ КОРАБЛЯ
	// Корабель починається на ROWS - SpaceshipROWS і закінчується на ROWS - 1.
	size_t ship_top = ROWS - SpaceshipROWS;
	size_t ship_bottom = ROWS - 1;
	// Корабель починається на (y_pos - SpaceshipCOLS / 2 + 1) і закінчується на (y_pos + SpaceshipCOLS / 2 - 1).
	size_t ship_left = y_pos - SpaceshipCOLS / 2 + 2;
	size_t ship_right = y_pos + SpaceshipCOLS / 2 - 1;

	for (int m = 0; m < countBigMeteors; m++) {
		// РОЗМІРИ МЕТЕОРИТА
		size_t meteor_top = BigMeteorPos[m][0];
		size_t meteor_bottom = BigMeteorPos[m][0] + BigMeteorX - 1;
		size_t meteor_left = BigMeteorPos[m][1];
		size_t meteor_right = BigMeteorPos[m][1] + BigMeteorY - 1;

		// ЗІТКНЕННЯ ВІДБУВАЄТЬСЯ, ЯКЩО НЕ ВИКОНУЄТЬСЯ ЖОДНА З УМОВ НЕ-ЗІТКНЕННЯ:
		if (!(
			// 1. Метеорит повністю праворуч від корабля
			meteor_left > ship_right ||
			// 2. Метеорит повністю ліворуч від корабля
			meteor_right < ship_left ||
			// 3. Метеорит повністю нижче корабля (коли він уже пройшов)
			meteor_top > ship_bottom ||
			// 4. Метеорит повністю вище корабля (коли він ще не долетів)
			meteor_bottom < ship_top
			))
		{
			return true; // Зіткнення виявлено
		}
	}
	return false;
}

void colisionMeteor() {

	for (size_t i = 0; i < countBigMeteors; i++)
	{
		for (size_t j = 0; j < countBullet; j++)
		{
			if (isShot(i,j)) {
				SCORE += 20;
				DeleteElement(i, BigMeteorPos, countBigMeteors);
				DeleteElement(j, BulletPos, countBullet);
				i--, j--;
				break;
			}
		}
	}
}



void UpdatePlayingfield(const size_t y_pos)						// Обновлення поля з застосуванням спавну куль руху корабля та ін
{	
	ClearScreen();
	colisionMeteor();
	if(CheckShipCollision(y_pos)) gameRunning= false;
	MoveShipInPlayingfield(y_pos);	
	SpawnShipBullet(y_pos);
	SpawnMeteor();
	MoveBigMeteor();
	MoveBullet();
	DrawBullets();
	DrawBigMeteor();
	PrintPlayingfield();
	

}


int main()
{
	srand((unsigned)time(NULL));
	setlocale(LC_ALL, "ukrainian");
	//MainMenu();
	

	while (gameRunning) {
		// 1. ВВІД (Input)
		if (_kbhit()) {
			int key = _getch();
			switch (key)
			{
			case 75://Влівo
				if(shipPos_y - 3 > 1) shipPos_y--;
				break;
			case 77://Вправо
				if (shipPos_y + 3 < COLS-2) shipPos_y++;
				break;
			}
		}

		UpdatePlayingfield(shipPos_y);
		Sleep(16);
		
	}

	for (size_t i = 0; i < countBullet; i++)
	{
		delete[]BulletPos[i];
	}
	delete[]BulletPos;
	for (size_t i = 0; i < countBigMeteors; i++)
	{
		delete[]BigMeteorPos[i];
	}
	delete[]BigMeteorPos;
	return 0;
}