#pragma once

#include <iostream>;
#include <fstream>;
#include <vector>;

class LogMessage {
private:
	Type mType_;
	std::string message_;
public:
	enum class Type
	{
		WARNING,
		ERROR,
		FATAL_ERROR,
		UNKNOWN_ERROR,
	};

	LogMessage(Type type, const std::string& message);
	Type type() const;
	const std::string& message() const;
};

class LogMessageHandler
{
private:
	std::shared_ptr<LogMessageHandler> nextHandler_ = nullptr;
public:
	virtual ~LogMessageHandler() {};
	std::shared_ptr<LogMessageHandler> setNext(std::shared_ptr<LogMessageHandler> nextHandler);
	virtual void handle(const LogMessage& logM);
};

class WarningHandler : public LogMessageHandler
{
public:
	void handle(const LogMessage& logM) override;
};

class ErrorHandler : public LogMessageHandler
{
private:
	std::ofstream fout;
public:
	ErrorHandler(const std::string& fileName);
	void handle(const LogMessage& logM) override;
	~ErrorHandler();
};

class FatalErrorHandler : public LogMessageHandler
{
public:
	void handle(const LogMessage& logM) override;
};

class UnknownErrorHandler : public LogMessageHandler
{
public:
	void handle(const LogMessage& logM) override;
};
