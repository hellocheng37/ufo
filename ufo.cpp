#include "stdafx.h"

#pragma comment(lib,"Winmm.lib")
#define HEIGHT 720 // 游戏画面尺寸
#define WIDTH 1280
#define PI 3.1415926
#define UFOA_life 1500
#define UFOB_life 150
#define UFOC_life 100
#define PLANE_life 200
#define Goal 1000
#define bulletNumber 1000
int score = 0;
int game_over = 0;
int Fire_mode_indicator = 1;
int Fire_mode_lifecycle = 1;

IMAGE img_bk, img_plane, temp_img,
img_ufoa, img_ufob, img_ufoc,
img_plane_bullet, img_ufoa_bullet, img_ufob_bullet,
Firstaidkit, Ammobox, Triplelaunch, Quadrupleshot;
int speed = 5;


struct vector
{
	float x, y;
};


struct triangle
{
	float ax, ay, bx, by, cx, cy;
};


struct  aircraft
{
	int x, y;
	int width;
	int height;
	int speed;
	int new_born_flg;
	int life;
};
aircraft plane, ufoa, ufob, ufoc;


struct  bullet
{
	float x, y;
	float vx, vy;
	int damage;
	int isExist;
	struct bullet* pnext;
};
bullet mybullet_buf[1000];
int mybullet_index = 0;//当前射击子弹数目
bullet* plane_bullet_list = NULL;
bullet* ufoa_bullet_list = NULL;
bullet* ufob_bullet_list = NULL;


enum GAMEINPUT
{
	NOINPUT = 0x0,
	UPINPUT = 0x1,
	DOWNINPUT = 0x2,
	LEFTINPUT = 0x4,
	RIGHTINPUT = 0x8,
	FIREINPUT = 0x10
};//按键输入的枚举列表
int input = NOINPUT;


enum PropType
{
	PROP_FIRSTAID,
	PROP_AMMOBOX,
	PROP_TRIPLE,
	PROP_QUADRUPLE,

};


struct Prop
{
	int x, y;
	enum PropType type;
	int life_frames;
	struct Prop* pnext;
}; Prop* prop_list = NULL;// 全局道具链表


void playShootMusic();
void playBoomMusic();
void playBoom2Music();
void playBoom3Music();
void playBgmMusic();
void clearBullet(bullet** pplist);
void clearALLBullet();
void dataInit();
void addProp(Prop** pplist, Prop* newProp);
void clearProp(Prop** pplist);







void goalScore(int x)
{
	TCHAR score[50];
	_stprintf_s(score, _T("目标:%d"), x);
	settextstyle(30, 0, _T("黑体"));
	outtextxy(1100,150, score);
}


void showBeginPicture()
{
	playBgmMusic();
	drawAlpha(&temp_img, 0, 0, &img_bk);
	drawAlpha(&temp_img, 200, 400, &img_plane);
	drawAlpha(&temp_img, 100, 120, &img_ufoa);
	putimage(0, 0, &temp_img);
	setbkmode(TRANSPARENT);// 字体透明
	settextcolor(BGR(0xFFEC8B));
	settextstyle(80, 0, _T("微软雅黑"));
	outtextxy(WIDTH / 2 - 100, 100, _T("飞机大战"));
	settextstyle(40, 0, _T("黑体"));
	settextcolor(0xFFA500);
	outtextxy(WIDTH / 2 - 100, 280, _T("W、S、A、D 移动"));
	outtextxy(WIDTH / 2 - 100, 340, _T("K 发射子弹"));
	outtextxy(WIDTH / 2 - 100, 400, _T("按任意键继续"));
	FlushBatchDraw();
	while (true) {
		for (int key = 'A'; key <= 'Z'; key++) {
			if (GetAsyncKeyState(key) & 0x8000) goto start;
		}
		for (int key = '0'; key <= '9'; key++) {
			if (GetAsyncKeyState(key) & 0x8000) goto start;
		}
		if (GetAsyncKeyState(VK_SPACE) & 0x8000) goto start;
		if (GetAsyncKeyState(VK_RETURN) & 0x8000) goto start;
		Sleep(20);
	}
start:;
	// 清除按键状态
	while (GetAsyncKeyState(VK_SPACE) & 0x8000) Sleep(10);
}


void show_game_Victory()
{
	mybullet_index = 0;
	Fire_mode_indicator = 1;
	Fire_mode_lifecycle = 1;
	settextcolor(BGR(0xFFEC8B));
	settextstyle(80, 0, _T("微软雅黑"));
	outtextxy(WIDTH / 2 - 160, 280, _T("GAME Victory"));
	outtextxy(WIDTH / 2 - 160, 360, _T("按空格键继续"));
	FlushBatchDraw();
	// 等待空格键按下
	while (1) {
		if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
			// 清除按键状态，避免立即再次触发
			while (GetAsyncKeyState(VK_SPACE) & 0x8000) Sleep(10);
			break;
		}
		Sleep(20);
	}
start:;
	// 清除按键状态
	while (GetAsyncKeyState(VK_SPACE) & 0x8000) Sleep(10);
	score = 0;
	game_over = 0;
	dataInit();
	clearALLBullet();
	clearProp(&prop_list);
	showBeginPicture();
}


void trget_Score()
{
	if (score >= Goal) show_game_Victory();
}


void showGameOver()
{
	mybullet_index = 0;
	Fire_mode_indicator = 1;
	Fire_mode_lifecycle = 1;
	settextcolor(BGR(0xFFEC8B));
	settextstyle(80, 0, _T("微软雅黑"));
	outtextxy(WIDTH / 2 - 160, 280, _T("GAME OVER"));
	outtextxy(WIDTH / 2 - 160, 360, _T("按空格键继续"));
	FlushBatchDraw();
	// 等待空格键按下
	while (1) {
		if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
			// 清除按键状态，避免立即再次触发
			while (GetAsyncKeyState(VK_SPACE) & 0x8000) Sleep(10);
			break;
		}
		Sleep(20);
	}
start:;
	// 清除按键状态
	while (GetAsyncKeyState(VK_SPACE) & 0x8000) Sleep(10);
	score = 0;
	game_over = 0;
	dataInit();
	clearALLBullet();
	clearProp(&prop_list);
	showBeginPicture();
}


float crossProduct(vector a, vector b)
{
	float tmp = a.x * b.y - a.y * b.x;
	return tmp;
}


vector getVector(float x1, float y1, float x2, float y2)
{
	vector tmp;
	tmp.x = x2 - x1;
	tmp.y = y2 - y1;
	return tmp;
}


triangle getPlaneTriangle()
{
	triangle tmp;
	tmp.ax = plane.x + plane.width / 2;
	tmp.ay = plane.y;
	tmp.bx = plane.x + plane.width;
	tmp.by = plane.y + plane.height;
	tmp.cx = plane.x;
	tmp.cy = plane.y + plane.height;
	return tmp;
}


int isPointTriangle(triangle tri, float x, float y)
{
	vector pa = getVector(tri.ax, tri.ay, x, y);
	vector pb = getVector(tri.bx, tri.by, x, y);
	vector pc = getVector(tri.cx, tri.cy, x, y);
	float t1 = crossProduct(pa, pb);
	float t2 = crossProduct(pb, pc);
	float t3 = crossProduct(pc,pa);
	return t1 * t2 >= 0 && t1 * t3 >= 0 && t2 * t3 >= 0;
}


void clearBullet(bullet** pplist)
{
	if (*pplist == NULL)
		return;
	bullet* cur = *pplist;
	while (cur != NULL)
	{
		cur->isExist = 0;
		cur = cur->pnext;
	}
}


void clearProp(Prop** pplist)
{
	if (*pplist == NULL)
		return;
	Prop* cur = *pplist;
	while (cur != NULL)
	{
		cur->life_frames = 0;
		cur = cur->pnext;
	}
}


void clearALLBullet()
{
	clearBullet(&plane_bullet_list);
	clearBullet(&ufoa_bullet_list);
	clearBullet(&ufob_bullet_list);
}


void showScore(int x,int y,int score)
{
	
	TCHAR score_text[50];
	_stprintf_s(score_text, _T("得分:%d"), score);
	settextstyle(40, 0, _T("黑体"));
	outtextxy(x, y, score_text);
}


void showhp(int x, int y, int hp)
{

	TCHAR hp_text[50];
	_stprintf_s(hp_text, _T("血量:%d"), hp);
	settextstyle(40, 0, _T("黑体"));
	outtextxy(x, y, hp_text);
}


void bulletHitPlane(bullet* bullet_list, int a)
{
	for (bullet* cur = bullet_list; cur != NULL; cur = cur->pnext)
	{
		float check_y = cur->y + a; 
		if ((cur->x > plane.x) && (cur->x < plane.x + plane.width))
		{
			if ((check_y > plane.y) && (check_y < plane.y + plane.height))
			{
				triangle tri = getPlaneTriangle();
				if (isPointTriangle(tri, cur->x, check_y))
				{
					plane.life -= cur->damage;
					cur->isExist = 0;
				}
			}
		}
	}
}


void listRemoveNode(bullet** pplist)
{
	if (*pplist == NULL) return;
	bullet* cur = *pplist;
	bullet* prev = NULL;
	while (cur != NULL)
	{
		if (cur->isExist == 0)
		{
			if (*pplist == cur)
			{
				*pplist = cur->pnext;
				free(cur);
				cur = *pplist;
			}
			else
			{
				prev->pnext = cur->pnext;
				free(cur);
				cur = prev;
			}
		}
		else
		{
			prev = cur;
			cur = cur->pnext;
		}
	}
}


Prop* createProp(int x, int y, enum PropType type, int frames)
{
	Prop* p = (Prop*)malloc(sizeof(Prop));
	p->x = x;
	p->y = y;
	p->type = type;
	p->life_frames = frames;
	p->pnext = NULL;
	return p;
}


bullet* creatUFOABullet(float vx, float vy)
{
	bullet* p = (bullet*)malloc(sizeof(bullet));
	p->x = ufoa.x + ufoa.width / 2 - 10;
	p->y = ufoa.y + ufoa.height / 2 - 90;
	p->damage = 10;
	p->vy = vy;
	p->vx = vx;
	p->isExist = 1;
	p->pnext = NULL;
	return p;
}


bullet* creatUFOBBullet(float vx, float vy)
{
	bullet* p = (bullet*)malloc(sizeof(bullet));
	p->x = ufob.x + ufob.width / 2 - 10;
	p->y = ufob.y + ufob.height / 2;
	p->damage = 35;
	p->vy = (int)(vy + 0.5);
	p->vx = (int)(vx + 0.5);;
	p->isExist = 1;
	p->pnext = NULL;
	return p;
}


bullet* creatPlanBullet(int x,int y,float vx, float vy)
{
	bullet* p = (bullet*)malloc(sizeof(bullet));
	p->x = plane.x + plane.width / 2 - 30 +x;
	p->y = plane.y+y;
	p->damage = 25;
	p->vy = (int)(vy + 0.5);
	p->vx = (int)(vx + 0.5);;
	p->isExist = 1;
	p->pnext = NULL;
	return p;
}


void aircraftReborn(aircraft* tmp, int life)
{
	tmp->new_born_flg = 1;
	tmp->life = life;
}


void aircraftLifeJudge()
{
	if (ufoa.life <= 0)
	{
		if (rand() % 100 < 25)
		{
			int drop_x = ufoa.x + ufoa.width / 2 - 25;
			int drop_y = ufoa.y + ufoa.height / 2 - 25;
			addProp(&prop_list, createProp(drop_x, drop_y, PROP_QUADRUPLE, 600));
		}
		playBoomMusic();
		aircraftReborn(&ufoa, UFOA_life);
		score += UFOA_life / 10;
	}
	if (ufob.life <= 0)
	{
		if (rand() % 100 < 30)
		{
			int drop_x = ufob.x + ufob.width / 2 - 25;
			int drop_y = ufob.y + ufob.height / 2 - 25;
			addProp(&prop_list, createProp(drop_x, drop_y, PROP_TRIPLE, 350));
		}
		playBoom2Music();
		aircraftReborn(&ufob, UFOB_life);
		score += UFOB_life / 10;
	}
	if (ufoc.life <= 0)
	{
		int r = rand() % 100;
		if (r < 40)      
		{
			int drop_x = ufoc.x + ufoc.width / 2 - 25;
			int drop_y = ufoc.y + ufoc.height / 2 - 25;
			addProp(&prop_list, createProp(drop_x, drop_y, PROP_FIRSTAID, 350));
		}
		else if (r < 60) 
		{
			int drop_x = ufoc.x + ufoc.width / 2 - 25;
			int drop_y = ufoc.y + ufoc.height / 2 - 25;
			addProp(&prop_list, createProp(drop_x, drop_y, PROP_AMMOBOX, 350));
		}
		playBoom3Music();
		aircraftReborn(&ufoc, UFOC_life);
		score += UFOC_life / 10;
	}
	if (plane.life <= 0)
	{
		game_over = 1;
	}
}


void bulletHitUFO(aircraft* tmp)
{
	for (bullet* cur = plane_bullet_list; cur != NULL; cur = cur->pnext)
	{
		if ((cur->x > tmp->x) && (cur->x < tmp->x + tmp->width))
		{
			if ((cur->y > tmp->y) && (cur->y < tmp->y + tmp->height/2))
			{
				tmp->life -= cur->damage;
				cur->isExist = 0;
			}
		}
	}
}


void ufoCrash(aircraft* tmp)
{
	triangle tri = getPlaneTriangle();
	if (isPointTriangle(tri, tmp->x + tmp->width / 2, tmp->y + tmp->height / 2)
		|| isPointTriangle(tri, tmp->x + tmp->width / 4, tmp->y + tmp->height / 2)
		|| isPointTriangle(tri, tmp->x + tmp->width - tmp->width / 4, tmp->y + tmp->height - tmp->height / 2))
	{
		plane.life -= tmp->life;
		tmp->life = 0;
	}
}


void ufoCrashJudge()
{
	ufoCrash(&ufoa);
	ufoCrash(&ufob);
	ufoCrash(&ufoc);
}


void listChangeXY(bullet** pplist)
{
	if (*pplist == NULL)
	{
		return;
	}
	bullet* cur = *pplist;
	while (cur != NULL)
	{
		cur->x += cur->vx;
		cur->y += cur->vy;
		if ((cur->y < -20) || (cur->y > HEIGHT) || (cur->x < -20) || (cur->x > WIDTH))
		{
			cur->isExist = 0;
		}
		cur = cur->pnext;
	}
}


void addProp(Prop** pplist, Prop* newProp)
{
	if (*pplist == NULL)
	{
		*pplist = newProp;
		return;
	}
	Prop* cur = *pplist;
	while (cur->pnext != NULL)
	{
		cur = cur->pnext;
	}
	cur->pnext = newProp;
}


void listPushBack(bullet** pplist, bullet* newNode)
{
	if (*pplist == NULL)
	{
		*pplist = newNode;
		return;
	}
	bullet* cur = *pplist;
	while (cur->pnext != NULL)
	{
		cur = cur->pnext;
	}
	cur->pnext = newNode;
}


void remainingBullets()//剩余子弹
{
	TCHAR b[50];
	_stprintf_s(b, _T("剩余子弹:%d"), (bulletNumber - mybullet_index));
	settextstyle(28, 0, _T("黑体"));
	outtextxy(1100, 100, b);
	if (mybullet_index >= 2000) {
		showGameOver();
	}
}


void ufoaMove()
{
	static int dir = 1;//fx
	static int cnt = 0;
	int ufoa_reload_cnt = 80;
	int ufoa_fire_num = 20;

	if (1 == ufoa.new_born_flg)
	{
		ufoa.new_born_flg = 0;
		ufoa.x = rand() % (WIDTH - ufoa.width);
		ufoa.y = -20;
	}
	if (ufoa.y > 300)
	{
		dir = 0;
	}
	else if (ufoa.y < -20)
	{
		dir = 1;
		ufoa.new_born_flg = 1;
	}
	if (1 == dir) ufoa.y += ufoa.speed;
	else ufoa.y -= ufoa.speed;

	if (++cnt % ufoa_reload_cnt == 0)
	{
		for (int i = 0; i < ufoa_fire_num; i++)
		{
			float angle = i * 2 * PI / ufoa_fire_num;
			float vx = 4 * sin(angle);
			float vy = 4 * cos(angle);
			listPushBack(&ufoa_bullet_list, creatUFOABullet(vx, vy));
		}
	}
	if (cnt > 9999) cnt = 0;
}


void ufobMove()
{
	static int step = ufob.speed;//fx
	static int cnt = 0;
	int ufob_reload_cnt = 60;
	if (1 == ufob.new_born_flg)
	{
		ufob.new_born_flg = 0;
		ufob.x = rand() % (WIDTH - ufob.width);
		ufob.y = -ufob.height;
	}
	if ((ufob.x <= 0) || (ufob.x + ufob.width >= WIDTH))
	{
		step = -step;
	}
	ufob.x += step;
	ufob.y++;
	if (ufob.y >= HEIGHT - ufob.height)
	{
		ufob.new_born_flg = 1;
	}
	if (++cnt % ufob_reload_cnt == 0)
	{
		listPushBack(&ufob_bullet_list, creatUFOBBullet(0, 5));
	}
	if (cnt > 9999) cnt = 0;
}


void ufocMove()
{
	static float dist_x = 0, dist_y = 0;
	static float tmp_x = 0, tmp_y = 0;
	static float vx = 0, vy = 0;
	float step = 1000 / ufoc.speed;
	if (1 == ufoc.new_born_flg)
	{
		ufoc.new_born_flg = 0;
		tmp_x = rand() % (WIDTH - ufoc.width);
		tmp_y = -ufoc.height;
		dist_x = plane.x - tmp_x;
		dist_y = plane.y - tmp_y;
		vx = dist_x / step;
		vy = dist_y / step;
	}
	tmp_x += vx;
	tmp_y += vy;
	ufoc.x = (int)(tmp_x + 0.5);
	ufoc.y = (int)(tmp_y + 0.5);
	if (ufoc.x < -ufoc.width)
	{
		ufoc.new_born_flg = 1;
	}
	else if (ufoc.x > WIDTH + ufoc.width)
	{
		ufoc.new_born_flg = 1;
	}
	if (ufoc.y >= HEIGHT)
	{
		ufoc.new_born_flg = 1;
	}
}


void updateAndDeleteProps()
{
	Prop* cur = prop_list;
	Prop* prev = NULL;
	while (cur != NULL)
	{
		cur->life_frames--;
		if (cur->life_frames <= 0)
		{
			if (prev == NULL)
			{
				prop_list = cur->pnext;
				free(cur);
				cur = prop_list;
			}
			else
			{
				prev->pnext = cur->pnext;
				free(cur);
				cur = prev->pnext;
			}
		}
		else
		{
			prev = cur;
			cur = cur->pnext;
		}
	}
}


void drawAllProps()
{
	for (Prop* cur = prop_list; cur != NULL; cur = cur->pnext)
	{
		IMAGE* img = NULL;
		switch (cur->type)
		{
		case PROP_FIRSTAID:  img = &Firstaidkit; break;
		case PROP_AMMOBOX:   img = &Ammobox; break;
		case PROP_TRIPLE:    img = &Triplelaunch; break;
		case PROP_QUADRUPLE: img = &Quadrupleshot; break;
		}
		if (img != NULL)
			drawAlpha(&temp_img, cur->x, cur->y, img);
	}
}


void checkPickupProp()
{
	Prop* cur = prop_list;
	Prop* prev = NULL;
	while (cur != NULL)
	{
		if (plane.x < cur->x + 30 && plane.x + plane.width > cur->x &&
			plane.y < cur->y + 30 && plane.y + plane.height > cur->y)
		{
			switch (cur->type)
			{
			case PROP_FIRSTAID:
				plane.life += 100;
				if (plane.life > PLANE_life) plane.life = PLANE_life;
				break;
			case PROP_AMMOBOX:
				mybullet_index -= 50;
				if (mybullet_index < 0) mybullet_index = 0;
				break;
			case PROP_TRIPLE:
				Fire_mode_indicator = 3;
				Fire_mode_lifecycle = 0;
				break;
			case PROP_QUADRUPLE:
				Fire_mode_indicator = 4;
				Fire_mode_lifecycle = 0;
				break;
			}
			if (prev == NULL)
			{
				prop_list = cur->pnext;
				free(cur);
				cur = prop_list;
				if (Fire_mode_lifecycle == 1000)
				{
					Fire_mode_indicator = 1;
					Fire_mode_lifecycle = 0;
				}
				else Fire_mode_lifecycle++;
			}
			else
			{
				prev->pnext = cur->pnext;
				free(cur);
				cur = prev->pnext;
				if (Fire_mode_lifecycle == 600)
				{
					Fire_mode_indicator = 1;
					Fire_mode_lifecycle = 0;
				}
				else Fire_mode_lifecycle++;
			}
		}
		else
		{
			prev = cur;
			cur = cur->pnext;
			if (Fire_mode_lifecycle == 600)
			{
				Fire_mode_indicator = 1;
				Fire_mode_lifecycle = 0;
			}
			else Fire_mode_lifecycle++;
		}
	}
}


/*
void bulletMove()
{
	for (int i = 0; i <= mybullet_index; i++)
	{
		mybullet_buf[i].x += mybullet_buf[i].vx;
		mybullet_buf[i].y += mybullet_buf[i].vy;
	}
}
*/


void ctrlFPS(int start_time)
{
	clock_t running_time = clock() - start_time;
	if (10 - running_time >= 0) Sleep(15 - running_time);
	TCHAR time_text[50];
	int FPS = 1000 / (clock() - start_time);
	_stprintf_s(time_text, _T("FPS:%d"), FPS);
	settextstyle(40, 0, _T("黑体"));
	outtextxy(0, 0, time_text);
}


void getInput()
{
	int reload_time = 100;
	static int fire_start = 0;
	int tmp = clock();
	if (GetAsyncKeyState('W') & 0x8000) input |= UPINPUT;
	if (GetAsyncKeyState('S') & 0x8000) input |= DOWNINPUT;
	if (GetAsyncKeyState('A') & 0x8000) input |= LEFTINPUT;
	if (GetAsyncKeyState('D') & 0x8000) input |= RIGHTINPUT;
	if (GetAsyncKeyState('K') & 0x8000)
	{
		if (tmp - fire_start >= reload_time)
		{
			input |= FIREINPUT;
			fire_start = tmp;
		}

	}
}


void onecreatBullet()
{
	playShootMusic();
	listPushBack(&plane_bullet_list, creatPlanBullet(0,0,0, -20));
	mybullet_index += 1;
}


void twocreatBullet()
{
	playShootMusic();
	listPushBack(&plane_bullet_list, creatPlanBullet(0,0,0, -20));
	listPushBack(&plane_bullet_list, creatPlanBullet(0,0,-10, -17.32));
	listPushBack(&plane_bullet_list, creatPlanBullet(0,0,10, -17.32));
	mybullet_index += 3;
}


void threecreatBullet()
{
	playShootMusic();
	listPushBack(&plane_bullet_list, creatPlanBullet(45,20,0, -20));
	listPushBack(&plane_bullet_list, creatPlanBullet(-45,20,0, -20));
	listPushBack(&plane_bullet_list, creatPlanBullet(15,0,0, -20));
	listPushBack(&plane_bullet_list, creatPlanBullet(-15,0,0, -20));
	mybullet_index += 4;
}


void dealInput()
{
	if ((input & UPINPUT) && (plane.y >= 0)) plane.y -= speed;
	if ((input & DOWNINPUT) && (plane.y <= HEIGHT - 110)) plane.y += speed;
	if ((input & LEFTINPUT) && (plane.x >= 0)) plane.x -= speed;
	if ((input & RIGHTINPUT) && (plane.x <= WIDTH - 110)) plane.x += speed;
	if (input & FIREINPUT)
	{
		if (Fire_mode_indicator == 1) 
		{
			onecreatBullet();
		}
		else if (Fire_mode_indicator == 3)
		{
			twocreatBullet();
		}
		else if (Fire_mode_indicator == 4)
		{
			threecreatBullet();
		}
		/*
		mybullet_buf[mybullet_index].x = plane.x + plane.width / 2;
		mybullet_buf[mybullet_index].y = plane.y;
		mybullet_buf[mybullet_index].vx = 0;
		mybullet_buf[mybullet_index].vy = -20;
		mybullet_index++;
		*/
	}
	input = NOINPUT;
}


void dataInit()
{
	plane.x = 600;
	plane.y = 640;
	plane.width = 120;
	plane.height = 60;

	ufoa.x = 0;
	ufoa.y = 300;
	ufoa.width = 300;
	ufoa.height = 300;
	ufoa.speed = 1;
	ufoa.new_born_flg = 1;

	ufob.x = 300;
	ufob.y = 0;
	ufob.width = 150;
	ufob.height = 150;
	ufob.speed = 2;
	ufob.new_born_flg = 1;

	ufoc.x = 10;
	ufoc.y = 10;
	ufoc.width = 100;
	ufoc.height = 100;
	ufoc.speed = 8;
	ufoc.new_born_flg = 1;

	plane.life = PLANE_life;
	ufoa.life = UFOA_life;
	ufob.life = UFOB_life;
	ufoc.life = UFOC_life;

}


void playBgmMusic()
{
	mciSendString(_T("close bgm"), NULL, 0, NULL);
	mciSendString(_T("open res\\bgm.mp3 alias bgm"), NULL, 0, NULL);
	mciSendString(_T("play bgm repeat"), NULL, 0, NULL);
}


void playBoomMusic()
{
	mciSendString(_T("close boom"), NULL, 0, NULL);
	mciSendString(_T("open res\\boom.mp3 alias boom"), NULL, 0, NULL);
	mciSendString(_T("play boom "), NULL, 0, NULL);
}


void playBoom2Music()
{
	mciSendString(_T("close boom2"), NULL, 0, NULL);
	mciSendString(_T("open res\\boom2.mp3 alias boom2"), NULL, 0, NULL);
	mciSendString(_T("play boom2 "), NULL, 0, NULL);
}


void playBoom3Music()
{
	mciSendString(_T("close boom3"), NULL, 0, NULL);
	mciSendString(_T("open res\\boom3.mp3 alias boom3"), NULL, 0, NULL);
	mciSendString(_T("play boom3 "), NULL, 0, NULL);
}


void playShootMusic()
{
	mciSendString(_T("close shoot"), NULL, 0, NULL);
	mciSendString(_T("open res\\shoot.mp3 alias shoot"), NULL, 0, NULL);
	mciSendString(_T("play shoot"), NULL, 0, NULL);
}


void loadRes()
{
	loadimage(&img_bk, _T("res\\background.png"));
	loadimage(&temp_img, _T("res\\background.png"));
	loadimage(&img_plane, _T("res\\plane.png"));
	loadimage(&img_ufoa, _T("res\\ufoa.png"));
	loadimage(&img_ufob, _T("res\\ufob.png"));
	loadimage(&img_ufoc, _T("res\\ufoc.png"));
	loadimage(&img_plane_bullet, _T("res\\plane_bullet.png"));
	loadimage(&img_ufoa_bullet, _T("res\\ufoa_bullet.png"));
	loadimage(&img_ufob_bullet, _T("res\\ufob_bullet.png"));
	loadimage(&Ammobox, _T("res\\Ammobox.png"));
	loadimage(&Firstaidkit, _T("res\\Firstaidkit.png"));
	loadimage(&Triplelaunch, _T("res\\Triplelaunch.png"));
	loadimage(&Quadrupleshot, _T("res\\Quadrupleshot.png"));
}//载入资源


void showBullet()
{
	listChangeXY(&plane_bullet_list);
	bulletHitUFO(&ufoa);
	bulletHitUFO(&ufob);
	bulletHitUFO(&ufoc);
	bulletHitPlane(ufoa_bullet_list,0);
	bulletHitPlane(ufob_bullet_list,60);

	listRemoveNode(&plane_bullet_list);
	for (bullet* cur = plane_bullet_list; cur != NULL; cur = cur->pnext)
	{
		drawAlpha(&temp_img, cur->x, cur->y, &img_plane_bullet);
	}
	listChangeXY(&ufoa_bullet_list);
	listRemoveNode(&ufoa_bullet_list);
	for (bullet* cur = ufoa_bullet_list; cur != NULL; cur = cur->pnext)
	{
		drawAlpha(&temp_img, cur->x, cur->y, &img_ufoa_bullet);
	}
	listChangeXY(&ufob_bullet_list);
	listRemoveNode(&ufob_bullet_list);
	for (bullet* cur = ufob_bullet_list; cur != NULL; cur = cur->pnext)
	{
		drawAlpha(&temp_img, cur->x, cur->y, &img_ufob_bullet);
	}
	/*
	bulletMove();
	for (int i = 0; i <= mybullet_index; i++)
	{
		drawAlpha(&temp_img, mybullet_buf[i].x, mybullet_buf[i].y, &img_plane_bullet);
	}
	*/
}


void showAircraft()
{
	drawAlpha(&temp_img, 0, 0, &img_bk);
	drawAlpha(&temp_img, plane.x, plane.y, &img_plane);
	drawAlpha(&temp_img, ufoa.x, ufoa.y, &img_ufoa);
	drawAlpha(&temp_img, ufob.x, ufob.y, &img_ufob);
	drawAlpha(&temp_img, ufoc.x, ufoc.y, &img_ufoc);
	//drawAlpha(&temp_img, 0, 0, &img_plane_bullet);
	//drawAlpha(&temp_img, 0, 0, &img_ufoa_bullet);
	//drawAlpha(&temp_img, 0, 0, &img_ufob_bullet);

	//drawAlpha(&temp_img, 200, 200, &Ammobox);
	//drawAlpha(&temp_img, 300, 300, &Firstaidkit);
	//drawAlpha(&temp_img, 400, 400, &Triplelaunch);
	//drawAlpha(&temp_img, 500, 500, &Quadrupleshot);
}


int main()
{
	dataInit();
	initgraph(WIDTH, HEIGHT);
	loadRes();
	clock_t start_time;
	showBeginPicture();
	BeginBatchDraw();//开始批量绘图
	srand(time(NULL));
	while (1)
	{
		start_time = clock();
		ufoaMove();
		ufobMove();
		ufocMove();
		getInput();
		dealInput();
		trget_Score();
		showAircraft();
		showBullet();
		ufoCrashJudge();
		aircraftLifeJudge();
		updateAndDeleteProps();
		drawAllProps();
		checkPickupProp();
		putimage(0, 0, &temp_img);
		//Sleep(10);
		remainingBullets();
		showScore(1100,0,score);
		showhp(1100, 50, plane.life);
		ctrlFPS(start_time);
		goalScore(Goal);
		FlushBatchDraw();//绘图完成
		if (game_over)
			showGameOver();
	}
	EndBatchDraw();//结束
	_getch();
	closegraph();


	return 0;
}
