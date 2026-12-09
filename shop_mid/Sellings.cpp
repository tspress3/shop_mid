#include "Sellings.hpp"

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double cashBox = rand() % 95000 + 40000;

void Selling()
{
	std::wstring chooseId, chooseCount;
	int id = 0;
	bool isSellingBegin = false;
	size_t count = 0;

	while (true)
	{
		ShowStorage();

		std::wcout << L"Введите ID товара для покупки или \"exit\" для завершения покупок: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit" && !isSellingBegin)
		{
			std::wcout << L"Завершение операции изменения цен\n\n";
			Sleep(1600);
			return;
		}
		else if (chooseId == L"exit" || chooseId == L"Exit")
		{
			// TO DO
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите ID товара для покупки или \"exit\" для завершения покупок: ";
				Getline(chooseCount);
				if (chooseCount == L"0")
				{
					std::wcout << L"Отмена\n\n";
					Sleep(800);
					return;
				}
				else if (IsNumber(chooseCount))
				{
					count = std::stoull(chooseCount);
					if (count < 1 || count > countArr[id])
					{
						std::wcout << L"Ошибка кол-ва. Остаток на складе: " << countArr[id] << L"\n";
						Sleep(1200);
					}
					else
					{
						int checkId = IsNotSame(id, idArrCheck, checkSize);
						if (checkId < 0)
						{
							ArrPushBack(idArrCheck, checkSize);
							ArrPushBack(nameArrCheck, checkSize);
							ArrPushBack(countArrCheck, checkSize);
							ArrPushBack(priceArrCheck, checkSize);
							ArrPushBack(totalPriceArrCheck, checkSize);

							checkSize++;
							idArrCheck[checkSize - 1] = idArr[id];
							nameArrCheck[checkSize - 1] = nameArr[id];
							countArrCheck[checkSize - 1] = countArr[id];
							priceArrCheck[checkSize - 1] = priceArrCheck[id];
							totalPriceArrCheck[checkSize - 1] = count * priceArr[id];

							
						}
						else
						{
							countArrCheck[checkId] += count;
							totalPriceArrCheck[checkId] += count * priceArr[id];
							countArr[id] -= count;
						}
						std::wcout << L"Товар добавлен в чек\n";
						if (!isSellingBegin)
						{
							isSellingBegin = true;
						}
						Sleep(800);
					}
				}
			}
		}
	}
}