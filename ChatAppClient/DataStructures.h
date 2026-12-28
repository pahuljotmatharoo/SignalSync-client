#pragma once
// gonna store all the data structures here for more modular code
#include <optional>
#include "./Messages/Message Templates/message.h"
#include "./Messages/Message Templates/message_s.h"
#include "./Network/NetworkClient.h"
#include "./Assets/File.h"
#include "./Messages/User Messages/UserMessage.h"
#include "./Messages/Group Messages/GroupMessage.h"
#include "./Assets/LockGuard.h"
#include "./Assets/SemaphoreLockGuard.h"
#include "./Assets/HttpRequest.h"
#include "./Assets/UnqiuePtr.h"
#include "./Assets/FileGroup.h"

// Lets have one thread soleley focused on updating UI every some milliseconds....

namespace SignalSync {
	constexpr bool FOREIGN_USER = true;
	constexpr bool CURRENT_USER = false;
	class DataStructures {
	public:
		DataStructures(QString t_selfUsername) : m_userMessagesLock{ 1 }, m_groupMessagesLock{ 1 }, m_groupsLock{ 1 },
												m_usersLock{ 1 }, m_userFileLock{ 1 }, m_groupFileLock{ 1 }, 
												m_selfUsername{ t_selfUsername } { initEncryptMap(); }
		void addMessage(const std::string& username, const std::string& message, std::string overall_sender = "");
		void addGroupMessage(const std::string& message, const std::string& username, const std::string& group);
		void addUser(const std::string& username, QPushButton* user_button);
		void addGroup(const std::string& group, QPushButton* group_button);
		void addUserFile(const std::string& filename, const std::string& username, QPushButton* file_button);
		void addGroupFile(const std::string& filename, const std::string& username, const std::string& group, QPushButton* file_button);
		void initEncryptMap();
		std::optional<UserMessage*> getUserMessage(QString username);
		std::optional<GroupMessage*> getGroupMessage(QString group_name);
		std::optional<FileUser*> getUserFile(QPushButton* file_button);
		std::optional<FileGroup*> getGroupFile(QPushButton* file_button);
		std::optional<QPushButton*> getUserButton(QString username);
		std::optional<QPushButton*> getGroupButton(QString group_name);
		std::vector<QPushButton*> getListUsers();
		std::vector<QPushButton*> getListGroups();
		std::size_t getNumOfGroups();
		bool removeUser(QString username);
		bool removeGroup(QString group_name);
		void encrypt(QString& message);
		QString decrypt(const std::string& message);
	private:
		std::unordered_map<QString, UniquePtr<UserMessage>> m_userMessages;
		std::unordered_map<QString, UniquePtr<GroupMessage>> m_groupMessages;
		std::unordered_map<QPushButton*, FileUser> m_userFiles;
		std::unordered_map<QPushButton*, FileGroup> m_groupFiles;
		std::unordered_map<QString, QPushButton*> m_users;
		std::unordered_map<QString, QPushButton*> m_groups;
		std::unordered_map<QChar, QChar> m_encryptMap;
		std::unordered_map<QString, std::vector<QPushButton*>> m_userToFiles;
		std::unordered_map<QString, std::vector<QPushButton*>> m_groupToFiles;
		std::binary_semaphore m_userMessagesLock;
		std::binary_semaphore m_groupMessagesLock;
		std::binary_semaphore m_groupsLock;
		std::binary_semaphore m_usersLock;
		std::binary_semaphore m_userFileLock;
		std::binary_semaphore m_groupFileLock;
		QString m_selfUsername;
	};
}