#include <iostream>
#include "NBC_Assignment.h"

#define STATUS_SIZE 4

int main()
{
	int status[STATUS_SIZE] = { 0, };			// HP, MP, ATK, DEF
	int level = 1, exp = 0;						// Level, EXP
	int p_HPPotion = 0, p_MPPotion = 0;			// HP Potion, MP Potion
	bool isRunning = true;						// 프로그램 실행 여부

	setStatus(status);							// 플레이어의 HP, MP, ATK, DEF를 입력받는 함수
	setPotion(5, p_HPPotion, p_MPPotion);		// 플레이어의 포션을 입력받은 개수로 초기화

	printMenu();								// 메뉴 출력

	while (isRunning)
	{
		std::cout << "번호를 선택해주세요: ";
		int menu;
		std::cin >> menu;

		switch (menu)
		{
		case 1:
			useHPPotion(status, p_HPPotion);
			break;
		case 2:
			useMPPotion(status, p_MPPotion);
			break;
		case 3:
			addATK(status);
			break;
		case 4:
			addDEF(status);
			break;
		case 5:
			printStatus(status, level, exp, p_HPPotion, p_MPPotion);
			break;
		case 6:
			expUp(status, level, p_HPPotion, p_MPPotion, exp, 1);
			break;
		case 0:
			isRunning = false;
			std::cout << "프로그램을 종료합니다." << std::endl;
			break;
		default:
			std::cout << "잘못된 입력입니다. 다시 입력해주세요." << std::endl;
			break;
		}
	}

	return 0;
}

void printMenu()
{
	std::cout << "=============================================" << std::endl;
	std::cout << "< 스탯 관리 시스템> " << std::endl;
	std::cout << "1. HP UP " << std::endl;
	std::cout << "2. MP UP" << std::endl;
	std::cout << "3. 공격력 UP" << std::endl;
	std::cout << "4. 방어력 UP" << std::endl;
	std::cout << "5. 현재 능력치" << std::endl;
	std::cout << "6. Level UP" << std::endl;
	std::cout << "0. 나가기" << std::endl;
}

// 플레이어의 포션을 입력받은 개수로 초기화
void setPotion(int count, int& p_HPPotion, int& p_MPPotion)
{
	p_HPPotion = count;
	p_MPPotion = count;
	std::cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 " << count << "개)" << std::endl;
}

// 플레이어의 HP, MP, ATK, DEF를 입력받는 함수
void setStatus(int* status)
{
	while (status[0] < 51 || status[1] < 51)	// HP와 MP는 50 초과이어야 합니다.
	{
		std::cout << "HP와 MP를 입력해주세요: ";
		std::cin >> status[0] >> status[1]; // HP, MP	

		if (status[0] < 51 || status[1] < 51)
		{
			std::cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << std::endl;
		}
	}

	std::cout << "공격력과 방어력을 입력해주세요: ";
	std::cin >> status[2] >> status[3]; // ATK, DEF
}

// HP 포션을 사용하여 HP를 20 회복하는 함수
void useHPPotion(int* status, int& p_HPPotion)
{
	if (p_HPPotion > 0)
	{
		status[0] += 20; // HP 20 회복
		p_HPPotion--;
		std::cout << "* HP가 20 증가되었습니다. 포션이 1개 차감됩니다." << std::endl;
		std::cout << "현재 HP: " << status[0] << std::endl;
		std::cout << "남은 HP 포션 수: " << p_HPPotion << std::endl;
	}
	else
	{
		std::cout << "포션이 부족합니다." << std::endl;
	}
}

// MP 포션을 사용하여 MP를 20 회복하는 함수
void useMPPotion(int* status, int& p_MPPotion)
{
	if (p_MPPotion > 0)
	{
		status[1] += 20; // MP 20 회복
		p_MPPotion--;
		std::cout << "* MP가 20 증가되었습니다. 포션이 1개 차감됩니다." << std::endl;
		std::cout << "현재 MP: " << status[1] << std::endl;
		std::cout << "남은 MP 포션 수: " << p_MPPotion << std::endl;
	}
	else
	{
		std::cout << "포션이 부족합니다." << std::endl;
	}
}

// 공격력을 2배로 증가시키는 함수
void addATK(int* status)
{
	status[2] <<= 1; // 공격력 2배
	std::cout << "* 공격력이 2배로 증가되었습니다." << std::endl;
	std::cout << "현재 공격력: " << status[2] << std::endl;
}

// 방어력을 2배로 증가시키는 함수
void addDEF(int* status)
{
	status[3] <<= 1; // 방어력 2배
	std::cout << "* 방어력이 2배로 증가되었습니다." << std::endl;
	std::cout << "현재 방어력: " << status[3] << std::endl;
}

// 현재 능력치와 레벨, 포션 개수를 출력하는 함수 (포인터 제거)
void printStatus(int* status, int level, int exp, int p_HPPotion, int p_MPPotion)
{
	std::cout << "* HP : " << status[0];
	std::cout << ", MP : " << status[1];
	std::cout << ", 공격력 : " << status[2];
	std::cout << ", 방어력 : " << status[3];
	std::cout << ", Level : " << level;
	std::cout << ", 경험치 : " << exp;
	std::cout << ", HP 포션 : " << p_HPPotion;
	std::cout << ", MP 포션 : " << p_MPPotion << std::endl;
}

// 레벨업 시 HP/MP 포션이 1개씩 지급되는 함수
void levelUp(int* status, int& level, int& p_HPPotion, int& p_MPPotion)
{
	level++; // 레벨 1 증가 (이제 실제 level 변수가 증가합니다)
	p_HPPotion++; // HP 포션 1개 지급
	p_MPPotion++; // MP 포션 1개 지급
	std::cout << "* 레벨업! HP/MP 포션이 지급됩니다." << std::endl;
	std::cout << "남은 HP/MP 포션 수 : " << p_HPPotion << "/" << p_MPPotion << std::endl;
}

void expUp(int* status, int& level, int& p_HPPotion, int& p_MPPotion, int& exp, int count)
{
	exp += count;
	std::cout << "* 경험치가 " << count <<  "증가하였습니다." << std::endl;
	
	int addLevel = exp / 6;	// 경험치가 6으로 나누어 떨어지는 횟수
	exp %= 6;				// 레벨업 후 남은 경험치

	if (addLevel > 0)		// 레벨업이 필요한 경우
	{
		for (int i = 0; i < addLevel; i++)
		{
			levelUp(status, level, p_HPPotion, p_MPPotion); // 레벨업 함수 호출
		}
	}

	std::cout << "현재 경험치: " << exp << std::endl;
}