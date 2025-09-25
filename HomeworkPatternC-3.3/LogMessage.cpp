
#include "LogMessage.h"

LogMessage::LogMessage(Type type, const std::string& message) :
	mType_(type), message_(message) {};

LogMessage::Type LogMessage::type() const
{
	return mType_;
}

const std::string& LogMessage::message() const
{
	return message_;
}

std::shared_ptr<LogMessageHandler> LogMessageHandler::setNext(std::shared_ptr<LogMessageHandler> nextHandler)
{
	nextHandler_ = nextHandler;
	return nextHandler;
}

void LogMessageHandler::handle(const LogMessage& logM) 
{
	if (nextHandler_)
	{
		nextHandler_->handle(logM);
	}
}

void WarningHandler::handle(const LogMessage& logM)
{
	if(logM.type() == LogMessage::Type::WARNING)
	{ 
		std::cout << "Warning: " << logM.message() << std::endl;
	}
	else
	{
		return LogMessageHandler::handle(logM);
	}
}

ErrorHandler::ErrorHandler(const std::string& fileName)
{
	fout.open(fileName, std::ofstream::app);
	if (!fout.is_open())
	{
		std::cout << "ErrorLog is not opened." << std::endl;
	}
}

void ErrorHandler::handle(const LogMessage& logM)
{
	if (logM.type() == LogMessage::Type::ERROR)
	{
		fout.seekp(0, std::ios::end);
		fout << "Error: " << logM.message() << std::endl;
		std::cout << "Error: " << logM.message() << std::endl;
	}
}

ErrorHandler::~ErrorHandler()
{
	fout.close();
}

void FatalErrorHandler::handle(const LogMessage& logM)
{
	if (logM.type() == LogMessage::Type::FATAL_ERROR)
	{
		std::cout << "Fatal error: " << logM.message() << std::endl;
		throw std::runtime_error("FATAL ERROR!");
	}
	else
	{
		return LogMessageHandler::handle(logM);
	}
};

void UnknownErrorHandler::handle(const LogMessage& logM)
{
	if (logM.type() == LogMessage::Type::UNKNOWN_ERROR)
	{
		throw std::runtime_error("UNKNOWN_ERROR: Message is not handled\n");
	}
	else
	{
		return LogMessageHandler::handle(logM);
	}
}