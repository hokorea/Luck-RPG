#define _CRT_SECURE_NO_WARNINGS
#define SCALE 100

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>

typedef enum {
	WARRIOR = 1,
	MAGE = 2,
	CLERIC = 3,
	ENEMY = -1
} Role;

typedef struct {
	const char* name;
	int hp, max_hp;
	int atk, def;
	Role role;
	int guarding;
	bool alive;
} Actor;

int rollDice(int sides);
int menu();
int deal_damage(int atk, int def, int guarding);
void battle(Actor* player, Actor* enemy);

int main(void) {
	srand(time(NULL));

	Actor player = { "Warrior", 30, 30, 7, 3, WARRIOR, 0, true };
	Actor enemy = { "Slime", 30, 30, 7, 3, ENEMY, 0, true };
	printf("%s HP: %d/%d\n", player.name, player.hp, player.max_hp);
	printf("%s HP: %d/%d\n", enemy.name, enemy.hp, enemy.max_hp);
	
	battle(&player, &enemy);

	return 0;
}

int rollDice(int sides) {
	printf("주사위를 굴리는 중...\n");

	int dice = 0;
	int delay = 50;

	for (int i = 0; i < 10; i++) {
		dice = rand() % sides + 1;
		printf("\r현재 눈금: %d", dice);
		fflush(stdout);

		Sleep(delay);
		delay += 40;
	}

	for (int i = 0; i < 3; i++) {
		dice = rand() % sides + 1;
		printf("\r현재 눈금: %d", dice);
		fflush(stdout);
		Sleep(delay);
	}
	printf("\n");

	return dice;
}

int menu() {
	int choose;
	printf("[1] 주사위\n");
	printf("[2] 스탯창 보기\n");
	printf("[3] 아이템\n");
	printf("[4] 도망간다\n");
	scanf("%d", &choose);
	return choose;
}

void battle(Actor* player, Actor* enemy) {
	int dice_num;

	while (player->alive && enemy->alive) {
		printf("\n--- Player Turn ---\n");
		switch (player->role)
		{
		// Warrior
		case WARRIOR:
			player->guarding = 0;

			dice_num = rollDice(6);

			switch (dice_num)
			{
				
			case 1: case 2: case 3:{
				int damage;
				damage = deal_damage(player->atk, enemy->def, enemy->guarding);

				enemy->hp -= damage;
				if (enemy->hp < 0) enemy->hp = 0;
				printf("%s의 공격!!\n%d의 피해를 입혔다!!\n", player->name, damage);
				break;
			}
			case 4: case 5:
				player->guarding = 1;
				printf("%s의 방어!!\n방어력이 두 배 증가했다!!\n", player->name);
				break;
			case 6: {
				int damage;
				damage = deal_damage(player->atk * 2, enemy->def, enemy->guarding);

				enemy->hp -= damage;
				if (enemy->hp < 0) enemy->hp = 0;
				printf("%s의 최강의 공격!!\n%d의 피해를 입혔다!!\n", player->name, damage);
				break;
			}
			}
			break;
		}

		if (enemy->hp <= 0) {
			enemy->hp = 0;
			printf("\n-------------------\n");
			printf("%s이/가 쓰러졌습니다.\n", enemy->name);
			printf("%s의 승리입니다!!!\n", player->name);
			enemy->alive = 0;
			return;
		}

		printf("\n--- Enemy Turn ---\n");
		switch (enemy->role)
		{
		case ENEMY:
			enemy->guarding = 0;

			dice_num = rollDice(6);


			switch (dice_num)
			{
				
			case 1: case 2: case 3:{
				int damage;
				damage = deal_damage(enemy->atk, player->def, player->guarding);

				player->hp -= damage;
				if (player->hp < 0) player->hp = 0;
				printf("%s의 공격!!\n%d의 피해를 입었다!!\n", enemy->name, damage);
				break;
			}
			case 4: case 5:
				enemy->guarding = 1;
				printf("%s의 방어!!\n방어력이 두 배 증가했다!!\n", enemy->name);
				break;
				
			case 6:{
				int damage;
				damage = deal_damage(enemy->atk * 2, player->def, player->guarding);

				player->hp -= damage;
				if (player->hp < 0) player->hp = 0;
				printf("%s의 최강의 공격!!\n%d의 피해를 입었다!!\n", enemy->name, damage);
				break;
			}
			}

			break;
		}

		if (player->hp <= 0) {
			printf("\n-------------------\n");
			printf("%s이/가 쓰러졌습니다.\n", player->name);
			printf("%s의 패배입니다..\n", player->name);
			player->alive = 0;
			return;
		}
	}
}

int deal_damage(int atk, int def, int guarding) {
	if (atk < 0) atk = 0;
	if (def < 0) def = 0;

	int effective_def = (guarding ? def * 2 : def);
	int numer = atk * SCALE;
	int denom = effective_def + SCALE;

	int damage = (numer + (denom / 2)) / denom;
	if (damage < 1) damage = 1;

	return damage;
}