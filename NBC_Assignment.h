#pragma once

void printMenu();

void setPotion(int count, int& p_HPPotion, int& p_MPPotion);

void setStatus(int* status);

void useHPPotion(int* status, int& p_HPPotion);

void useMPPotion(int* status, int& p_MPPotion);

void addATK(int* status);

void addDEF(int* status);

void printStatus(int* status, int level, int ext, int p_HPPotion, int p_MPPotion);

void levelUp(int* status, int& level, int& p_HPPotion, int& p_MPPotion);

void expUp(int* status, int& level, int& p_HPPotion, int& p_MPPotion, int& exp, int count);