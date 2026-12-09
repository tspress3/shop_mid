#include "Accounts.hpp"

size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

std::wstring* loginArr = new std::wstring[userSize]{ L"admin",L"user1",L"user2" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin",L"user1",L"user2" };
std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin",L"Admin",L"User" };
unsigned int* userIdArr = new unsigned int[userSize] {0, 1, 2};

double* salesArr = new double[userSize] {};
double* fineArr = new double[userSize] {};

size_t maxLogin = 12;
size_t minLogin = 5;
size_t minPass = 8;
size_t maxPass = 16;
std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;
bool isSetCreated = false;


void ChangeAccounts()
{
	std::wstring choose;

	if (!isSetCreated)
	{
		CreateSet();
	}

	while (true)
	{

		system("cls");

		std::wcout << L"\n\n\t\t\tРедактор учётных записей\n\n";

		std::wcout << L"1 - Создать новый аккаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровни доступа\n";

		std::wcout << L"5 - Редактировать премии и штрафы сотрудников\n";
		std::wcout << L"6 - Удалить аккаунт\n";

		std::wcout << L"0 - Выход\n\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateNewAccount();
		}
		else if (choose == L"2")
		{
			ShowUsers();
		}
		else if (choose == L"3")
		{
			ChangePass();
		}
		else if (choose == L"4")
		{
			ChangeStatus();
		}
		else if (choose == L"5")
		{

		}
		else if (choose == L"6")
		{
			DeleteAccount();
		}
		else if (choose == L"7")
		{

		}
		else if (choose == L"8")
		{

		}
		else if (choose == L"0")
		{
			std::wcout << L"Выход из редактора учётных записей\n";
			Sleep(1500);
			break;
		}
		else
		{

			Err();
		}
	}
}

void CreateNewAccount()
{
	std::wstring chooseLogin, chooseStatus, choosePass, choose;

	while (true)
	{
		while (true)
		{
			system("cls");
			std::wcout << L"Введите логин нового пользователя или \"exit\" для выхода: ";
			Getline(chooseLogin);
			if (chooseLogin == L"exit" || chooseLogin == L"Exit")
			{
				std::wcout << L"Отмена создания учетной записи\n\n";
				Sleep(1500);
				return;
			}
			if (CheckLogin(chooseLogin))
			{
				break;

			}
			else
			{
				Err();
			}
		}
		while (true)
		{
			system("cls");
			std::wcout << L"Введите пароль нового пользователя или \"exit\" для выхода: ";
			Getline(chooseLogin);
			if (choosePass == L"exit" || choosePass == L"Exit")
			{
				std::wcout << L"Отмена создания учетной записи\n\n";
				Sleep(1500);
				return;
			}
			if (CheckPass(choosePass))
			{
				break;

			}
			else
			{
				Err();
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Введите роль нового пользователя или \"exit\" для выхода: \n";
			std::wcout << L"1 - Сотрудник\n";
			std::wcout << L"2 - Администратор\n";
			std::wcout << L"Ввод: ";


			Getline(choose);
			if (choosePass == L"exit" || choosePass == L"Exit")
			{
				std::wcout << L"Отмена создания учетной записи\n\n";
				Sleep(1500);
				return;
			}
			if (choose == L"1")
			{
				chooseStatus = L"User";
				break;

			}
			else if (choose == L"2")
			{
				std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
				Getline(choose);
				if (choose == passArr[0])
				{
					chooseStatus = L"Admin";
					break;
				}

			}
			else
			{
				Err();
			}
		}

		while (true)
		{
			system("cls");

			std::wcout << L"Логин: " << chooseLogin << L"\n";
			std::wcout << L"Пароль: " << choosePass << L"\n";
			std::wcout << L"Роль: " << chooseStatus << L"\n\n";
			std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
			Getline(choose);

			if (choose == L"1")
			{
				std::wcout << L"Создание аккаунта";
				for (size_t i = 0; i < 5; i++)
				{
					Sleep(500);
					std::wcout << L".";
				}
				Sleep(500);
				ArrPushBack(userIdArr, userSize);
				ArrPushBack(loginArr, userSize);
				ArrPushBack(passArr, userSize);
				ArrPushBack(statusArr, userSize);
				ArrPushBack(salesArr, userSize);
				ArrPushBack(fineArr, userSize);
				userSize++;
				userIdArr[userSize - 1] = userSize - 1;
				loginArr[userSize - 1] = chooseLogin;
				passArr[userSize - 1] = choosePass;
				statusArr[userSize - 1] = chooseStatus;
				salesArr[userSize - 1] = 0.0;
				fineArr[userSize - 1] = 0.0;
				std::wcout << L"\n\nУчетная запись создана\n";
				Sleep(1600);
				break;


			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}



	}
}

void ShowUsers(int mode)
{
	if (mode == 0)
	{
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(maxLogin + 2) << L"Логин\t" << std::setw(maxPass) << L"Пароль\t\t"
			<< std::setw(statusArr[0].size() + 1) << L"Роль\t\t" << L"   Продажи\t\t" << L"Штрафы\n\n";

		for (size_t i = 0; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t"
				<< std::setw(maxPass) << passArr[i] << "\t" << std::setw(statusArr[0].size() + 1)
				<< statusArr[i] << L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] << L"\t\t" << fineArr[i] << L"\n";
		}
		std::wcout << L"\n";

	}
	if (mode == 1)
	{
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(maxLogin + 2) << L"Логин\t" << std::setw(maxPass) << L"Пароль\t\t"
			<< std::setw(statusArr[0].size() + 1) << L"Роль\t\t" << L"   Продажи\t\t" << L"Штрафы\n\n";

		for (size_t i = 1; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t"
				<< std::setw(maxPass) << passArr[i] << "\t" << std::setw(statusArr[0].size() + 1)
				<< statusArr[i] << L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] << L"\t\t" << fineArr[i] << L"\n";
		}
		std::wcout << L"\n";

	}
	system("pause");
}

void ChangePass()
{
	std::wstring chooseId, currentPass, newPass, verifyPass, choose, chooseStatus;
	int id = 0;
	while (true)
	{
		if (currentStatus == L"SuperAdmin")
		{
			ShowUsers();
		}
		else  if (currentStatus == L"Admin")
		{
			ShowUsers(1);
		}
		else
		{
			std::wcerr << L"_CHANGE_PASS_ACCESS_ERROR_\n\n";
		}


		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена изменения пароля\n\n";
			Sleep(1600);
			return;
		}

		if (currentStatus == L"SuperAdmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
			{
				Err();
				continue;
			}
		}
		else if (currentStatus == L"Admin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1)
			{
				Err();
				continue;

			}

		}
		else
		{
			continue;
		}


	}
}

void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	int id = 0;
	while (true)
	{
		if (currentStatus != L"SuperAdmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}

		system("cls");

		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена изменения роли\n\n";
			Sleep(1600);
			return;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1)
			{
				Err();

			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Введите роль  пользователя или \"exit\" для выхода: \n";
					std::wcout << L"1 - Сотрудник\n";
					std::wcout << L"2 - Администратор\n";
					std::wcout << L"Ввод: ";


					Getline(choose);
					if (choose == L"exit" || choose == L"Exit")
					{
						std::wcout << L"Отмена изменения роли\n\n";
						Sleep(1500);
						return;
					}
					if (choose == L"1")
					{
						chooseStatus = L"User";
						break;

					}
					else if (choose == L"2")
					{
						std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
						Getline(choose);
						if (choose == passArr[0])
						{
							chooseStatus = L"Admin";
							break;
						}

					}
					else
					{
						Err();
					}
				}
				while (true)
				{
					system("cls");
					std::wcout << statusArr[id] << L" -----> " << chooseStatus << L"\n\n";
					std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
					Getline(choose);
					if (choose == L"1")
					{
						statusArr[id] = chooseStatus;
						std::wcout << L"Успешно\n\n";
						Sleep(1000);
						return;
					}
					else if (choose == L"2")
					{
						std::wcout << L"Отмена\n\n";
						Sleep(1000);
						break;
					}
					else
					{
						Err();
					}
				}
			}

		}
		else
		{
			Err();
		}

	}
}

void DeleteAccount()
{
	std::wstring chooseId, pass, verifyPass, choose;
	int id = 0;

	while (true)
	{
		ShowUsers(1);

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: \n";


		Getline(chooseId);
		if (choose == L"exit" || choose == L"Exit")
		{
			std::wcout << L"Отмена удаления учетной записи\n\n";
			Sleep(1500);
			return;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1)
			{
				Err();
			}
			else if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
			{
				std::wcout << L"Вы не можете удалить другого администратора\n\n";
				Sleep(1500);
				continue;
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Удалить пользователя " << loginArr[id] << L"?\n";

					std::wcout << "Введите свой пароль для подтверждения удаления  или \"exit\" для выхода: ";
					Getline(pass);
					if (pass == L"exit" || pass == L"Exit")
					{
						std::wcout << L"Отмена\n\n";
						Sleep(1500);
						break;
					}
					std::wcout << L"Повторите пароль: ";
					Getline(verifyPass);

					if (pass == verifyPass && pass == passArr[currentId])
					{
						std::wcout << L"Удаление аккаунта";
						for (size_t i = 0; i < 5; i++)
						{
							Sleep(500);
							std::wcout << L".";
						}
						Sleep(500);

						ArrDeleteByIndex(userIdArr, userSize, id);
						ArrDeleteByIndex(loginArr, userSize, id);
						ArrDeleteByIndex(passArr, userSize, id);
						ArrDeleteByIndex(statusArr, userSize, id);
						ArrDeleteByIndex(salesArr, userSize, id);
						ArrDeleteByIndex(fineArr, userSize, id);
						userSize--;
						for (size_t i = id; i < userSize; i++)
						{
							userIdArr[id] = i;
						}
						if (id < currentId)
						{
							currentId--;
						}
						std::wcout << L"\n\nАккаунт удалён!\n";
						Sleep(1500);
						break;
					}
					else
					{
						std::wcout << L"Ошибка верификации\n";
						Err();
					}


				}
			}
		}

	}
}

void CreateSet()
{
	for (wchar_t i = L'0'; i <= L'9'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'A'; i <= L'Z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'a'; i <= L'z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'!'; i <= L'~'; i++)
	{
		passSymbols.insert(i);
	}
}

bool CheckLogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"Ошибка длины логина. Допустимо от " << minLogin << L" до " << maxLogin << L" символов\n\n";
		Sleep(1500);
		return false;
	}

	int count = 0;
	for (size_t i = 0; i < userSize; i++)
	{
		if (login == loginArr[i])
		{
			std::wcout << L"Такой пользователь уже создан\n\n";
			Sleep(1500);
			return false;
		}
		for (size_t i = 0; i < login.size(); i++)
		{

			if (!loginSymbols.count(login[i]))
			{
				std::wcout << L"Некорректные символы логина!\n";
				std::wcout << L"Допустмые символы: A-Z, a-z, 0-9\n\n";
				Sleep(2000);
				return false;
			}
			else if (count < 3 && (login[i] >= L'A' && login[i] <= L'Z') || (login[i] >= L'a' && login[i] <= L'z'))
			{
				count++;
			}
		}
		if (count >= 3)
		{
			return true;
		}
		else
		{
			std::wcout << L"Слишком мало буквенных символов в логине. Минимум " << 3 << L"\n\n";
			Sleep(2000);
			return false;
		}
		return true;
	}

}

bool CheckPass(const std::wstring& pass)
{
	if (pass.size() < minPass || pass.size() > maxPass)
	{
		std::wcout << L"Ошибка длины пароля. Допустимо от " << minPass << L" до " << maxPass << L" символов\n\n";
		Sleep(1500);
		return false;
	}

	int symbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;


	for (size_t i = 0; i < pass.size(); i++)
	{

		if (!passSymbols.count(pass[i]))
		{
			std::wcout << L"Некорректные символы пароля!\n";
			std::wcout << L"Допустмые символы: A-Z, a-z, 0-9 + спец символы\n\n";
			Sleep(2000);
			return false;
		}

		if (std::iswdigit(pass[i]) && numberCount < 3)
		{
			numberCount++;
		}
		else if (pass[i] >= L'A' && pass[i] <= 'Z' && letterCapCount < 1)
		{
			letterCapCount++;
		}
		else if (pass[i] >= L'a' && pass[i] <= 'z' && letterCount < 4)
		{
			letterCount++;
		}
		else
		{
			symbolCount++;
		}


	}
	if (symbolCount > 0 && letterCount > 3 && letterCapCount > 0 && numberCount > 1)
	{
		return true;
	}
	else
	{
		std::wcout << L"Некорректный пароль! Минимальные требования: \n";
		std::wcout << L"Цифры - 2\n";
		std::wcout << L"Нижний регистр букв - 4\n";
		std::wcout << L"Верхний регистр букв - 1\n";
		std::wcout << L"Спец символы - 1 \n\n";
		Sleep(2000);
		return false;
	}
	return true;

}