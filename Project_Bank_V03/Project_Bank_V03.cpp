#include <iostream>
#include <iomanip>
#include "BankLibh.h"
#include "MyStringLib.h"

using namespace std;

const string ClientsFile = "Clients_Lists.txt";
const string UsersFile = "Users_Lists.txt";
vector <sUser> vUsers;
sUser CurrentUser;   // ONE definition
sClient CurrentClient;
vector <sClient> vClients;

void Login()
{
	vUsers = BankLib::LoadUsersDataFromFile(UsersFile);

	do
	{
		BankLib::PrintLoginScreen();

		string UserName = BankLib::ReadUserName();
		string Password = BankLib::ReadPassword();

		if (BankLib::FindUserByNameAndPassword(UserName, Password, CurrentUser))
			BankLib::StartBankSystem();
		else
		{
			BankLib::PrintLoginScreen();
			cout << "\nInvalid UserName/Password ...";
			system("pause>0");
		}

	} while (true);
}
// ATM System

//--------------- Quick WithDrw ------------------------
void ShowQuickWithDrawScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tQucik Withdraw\n";
	cout << "===========================================\n";
	cout << "\t[1] 20\t\t[2] 50\n";
	cout << "\t[3] 100\t\t[4] 200\n";
	cout << "\t[5] 400\t\t[6] 600\n";
	cout << "\t[7] 800\t\t[8] 1000\n";
	cout << "\t[9] Exit\n";
	cout << "===========================================\n";
	cout << "Your Balance is " << CurrentClient.AccountBalance;
}
void PerformQuickWithDrawOption()
{
	ShowQuickWithDrawScreen();
	DrawFromClientAccount();
	ShowGoBackMessage();


}


//-----------------------------------------------------



void PerformATMOperations(enATMMenu Option)
{
	system("cls");

	switch (Option)
	{
	case enATMMenu::enQuickWithDraw:
		PerformQuickWithDrawOption();//Already Done
		break;
	case enATMMenu::enNormalWithDraw:
		PerformNormalWithDrawOption();//Already Done
		break;
	case enATMMenu::enDeposit:
		DepositOption();//Already Done
		break;
	case enATMMenu::enCheckBalance:
		PerformenCheckBalanceOption();//Already Done
		break;
	}
}
void DisplayATMMenu()
{
	cout << "===========================================\n";
	cout << "           ATM Menu Screen\n";
	cout << "===========================================\n";
	cout << "[1] Quick WithDraw.\n";
	cout << "[2] Normal WithDraw.\n";
	cout << "[3] Deposit.\n";
	cout << "[4] Check Balance.\n";
	cout << "[5] Logout.\n";
	cout << "===========================================\n";
}
void StartATMSystem()

{
	enATMMenu UserChoice;
	do
	{
		system("cls");
		DisplayATMMenu();
		UserChoice = (enATMMenu)BankLib::ReadUserChoice("\nChoose what do you want to do (1 to 5) : ");

		if (UserChoice != enATMMenu::enLogout)
			PerformATMOperations(UserChoice);
	} while (UserChoice != enMenuOptions::eLogout);
}

bool FindClientByNameAndPinCode(const string& AccountNumber, const string& PinCode)
{

	for (short i = 0; i < vClients.size(); i++)
	{
		if (vClients[i].AccountNumber == AccountNumber && vClients[i].PinCode ==PinCode)
		{
			CurrentClient = vClients[i];
			return true;
		}
	}
	return false;
}
void ATMLogin()

{
	vClients = BankLib::LoadClientsDataFromFile(ClientsFile);

	do
	{
		BankLib::PrintLoginScreen();

		string AccountNumber = BankLib::ReadClientAccountNumber();
		string PinCode = BankLib::ReadClientPinCode();

		if (FindClientByNameAndPinCode(AccountNumber, PinCode))
			StartATMSystem();
		else
		{
			BankLib::PrintLoginScreen();
			cout << "\nInvalid AccountNumber/PinCode ...";
			system("pause>0");
		}

	} while (true);
}

int main()
{



	system("pause>0");
}
