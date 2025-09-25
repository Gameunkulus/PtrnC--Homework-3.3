// HomeworkPatternC-3.3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include "LogMessage.h"

int main()
{
	auto wh = std::make_shared<WarningHandler>();
	auto eh = std::make_shared<ErrorHandler>("ErrorLog.txt");
	auto feh = std::make_shared<FatalErrorHandler>();
	auto ueh = std::make_shared<UnknownErrorHandler>();
	feh->setNext(eh)->setNext(wh)->setNext(ueh);

	LogMessage WLM(LogMessage::Type::WARNING, "Warning message");
	LogMessage ELM(LogMessage::Type::ERROR, "Error message");
	LogMessage ELM2(LogMessage::Type::ERROR, "Error2 message ");
	LogMessage FELM(LogMessage::Type::FATAL_ERROR, "Fatal error message");
	LogMessage UELM(LogMessage::Type::UNKNOWN_ERROR, "Unknown error message");
	std::vector<LogMessage> logMessages = { WLM, ELM, ELM2, FELM, UELM };

	for (const LogMessage& i : logMessages)
	{
		try
		{
			feh->handle(i);
		}
		catch (std::exception& e)
		{
			std::cout << e.what() << std::endl;
		}
	}
	return 0;
}
