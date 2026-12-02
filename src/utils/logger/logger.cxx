#include "logger.hh"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <opencv2/core/utils/logger.defines.hpp>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>

<<<<<<< HEAD
#define OPEN_CV_CATEGORY_NAME "OpenCV"
=======
#include "utils/config/config-manager.hh"
#include "utils/thread/thread-manager.hh"
>>>>>>> 558fe03dc76e055d850491f602630b2e40621691

namespace utils
{
    namespace logger
    {
        void Logger::LogPlain(std::string message)
        {
            output_stream << message;
        }

        void Logger::LogPlain(std::string message, LogLevel level)
        {
            if (level > logging_level)
            {
                return;
            }

            output_stream << message;
        }

        bool Logger::Log(std::string category_name, std::string message,
                         LogLevel level)
        {
            if (level > logging_level)
            {
                return false;
            }

            time_t timestamp;
            time(&timestamp);

            output_stream << std::put_time(std::localtime(&timestamp),
                                           "%d-%m-%Y %X")
                          << ": ";

            output_stream << "[" << level << "]";

            if (!thread::ThreadManager::instance().IsMainThread())
            {
                output_stream
                    << "[Thread-"
                    << thread::ThreadManager::instance().GetCurrentThreadId()
                    << "]";
            }

            output_stream << "[" << category_name << "]: ";

            output_stream << message << std::endl;

            return true;
        }

        void Logger::Init()
        {
            logging_level = config::ConfigManager::instance()
                                .getGeneralSettings()
                                .getLoggingLevel();

            std::ostringstream sb;

            sb << "New logging session initialized at log_level: ";
            sb << logging_level;

            Log("Logger", sb.str(), LogLevel::INFO);

            installOpenCvLogging();
        }

        Logger::Logger()
            : logging_level(LogLevel::INFO)
            , output_stream(getLogFileBuffer())
        {}

        Logger::~Logger()
        {
            if (file_stream.has_value() && file_stream->is_open())
            {
                file_stream->close();
            }
        }

        std::streambuf* Logger::getLogFileBuffer()
        {
            std::string log_file = config::ConfigManager::instance()
                                       .getGeneralSettings()
                                       .getLogFile();

            if (log_file.length() == 0)
            {
                return std::cout.rdbuf();
            }

            std::streambuf* buf;
            file_stream = std::ofstream();

            file_stream->open(log_file);
            buf = file_stream->rdbuf();

            return buf;
        }

        static void openCVCustomLog(cv::utils::logging::LogLevel level, const char* msg)
        {
            if (!msg) return;                       // args can be null
            switch (level) {
                case cv::utils::logging::LOG_LEVEL_FATAL:
                    Logger::Logger::instance().Log(OPEN_CV_CATEGORY_NAME, msg, Logger::LogLevel::CRITICAL);
                    break;
                case cv::utils::logging::LOG_LEVEL_ERROR:
                    Logger::Logger::instance().Log(OPEN_CV_CATEGORY_NAME, msg, Logger::LogLevel::ERROR);
                    break;
                case cv::utils::logging::LOG_LEVEL_WARNING:
                    Logger::Logger::instance().Log(OPEN_CV_CATEGORY_NAME, msg, Logger::LogLevel::WARNING);
                    break;
                case cv::utils::logging::LOG_LEVEL_INFO:
                    Logger::Logger::instance().Log(OPEN_CV_CATEGORY_NAME, msg, Logger::LogLevel::INFO);
                    break;
                default:
                    Logger::Logger::instance().Log(OPEN_CV_CATEGORY_NAME, msg, Logger::LogLevel::TRACE);
                    break;
            }
        }

        static void openCVCustomLogEx(cv::utils::logging::LogLevel level, const char* tag,
                                 const char*, int,
                                 const char*, const char* msg)
        {
            if (!msg) return;
            std::string text = "";
            if (tag)
            {
                text += std::string("[") + tag + std::string("]");
            }

            text += msg;

            openCVCustomLog(level, text.c_str());
        }

        void Logger::installOpenCvLogging()
        {
            cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_INFO);
            cv::utils::logging::internal::replaceWriteLogMessage(openCVCustomLog);
            cv::utils::logging::internal::replaceWriteLogMessageEx(openCVCustomLogEx);
        }
    }
}
