#include "DataStructures.h"

namespace SignalSync {

	void DataStructures::addMessage(const std::string& username, const std::string& message, std::string overall_sender) {
		QString message_decrypted = decrypt(message);

		{
			LockGuard guard(m_userMessagesLock);
			QString converted_username = QString::fromStdString(username);
			if (m_userMessages.find(converted_username) == m_userMessages.end()) {
				m_userMessages.emplace(converted_username, UniquePtr<UserMessage>(UserMessage(converted_username)));
			}
			if (overall_sender == m_selfUsername) {
				m_userMessages[converted_username]->addMessage(std::make_pair(CURRENT_USER, message_decrypted));
			}
			else {
				m_userMessages[converted_username]->addMessage(std::make_pair(FOREIGN_USER, message_decrypted));
			}
		}
	}

	void DataStructures::addGroupMessage(const std::string& message, const std::string& username, const std::string& group) {
		QString message_decrypted = decrypt(message);

		{
			LockGuard guard(m_groupMessagesLock);
			QString converted_username = QString::fromStdString(username);
			QString converted_group = QString::fromStdString(group);
			if (m_groupMessages.find(converted_group) == m_groupMessages.end()) {
				m_groupMessages.insert(std::make_pair(converted_group, UniquePtr<GroupMessage>(GroupMessage(converted_group))));
			}

			// this is in the case where the group is not found

			//if (m_groups.find(converted_group) == m_groups.end()) {
			//	QPushButton* group_button = createAndStyleButton(converted_group);
			//	LockGuard guard(m_groupsLock);
			//	m_groups.insert(std::make_pair(converted_group, group_button));
			//}

			m_groupMessages[converted_group]->addMessage(converted_username, FOREIGN_USER, converted_username + ":" + message_decrypted);
		}
	}

	void DataStructures::addUser(const std::string& username, QPushButton* user_button) {
		LockGuard guard(m_usersLock);
		QString converted_username = QString::fromStdString(username);
		if ((m_users).find(converted_username) == (m_users).end()) {
			m_users.insert(std::make_pair(converted_username, user_button));
		}
	}

	void DataStructures::addGroup(const std::string& group, QPushButton* group_button) {
		LockGuard guard(m_groupsLock);
		QString converted_group = QString::fromStdString(group);
		if ((m_groups).find(converted_group) == (m_groups).end()) {
			m_groups.insert(std::make_pair(converted_group, group_button));
		}
	}

	void DataStructures::addUserFile(const std::string& filename, const std::string& username, QPushButton* file_button) {
		LockGuard guard(m_userFileLock);
		if ((m_userFiles).find(file_button) == (m_userFiles).end()) {
			m_userFiles.emplace(file_button, FileUser(filename, username));
		}
		m_userToFiles[QString::fromStdString(username)].push_back(file_button);
	}

	void DataStructures::addGroupFile(const std::string& filename, const std::string& username, const std::string& group, QPushButton* file_button) {
		LockGuard guard(m_groupFileLock);
		if ((m_groupFiles).find(file_button) == (m_groupFiles).end()) {
			m_groupFiles.emplace(file_button, FileGroup(filename, username, group));
		}
		m_groupToFiles[QString::fromStdString(group)].push_back(file_button);
	}

	void DataStructures::initEncryptMap() {
		QString uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
		QString lowercase = "abcdefghijklmnopqrstuvwxyz";
		QString digits = "0123456789";
		QString symbols = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";

		for (int i = 0; i < 26; i++) {
			(m_encryptMap)[uppercase[i]] = uppercase[25 - i];
		}

		for (int i = 0; i < 26; i++) {
			(m_encryptMap)[lowercase[i]] = lowercase[25 - i];
		}

		for (int i = 0; i < 10; i++) {
			(m_encryptMap)[digits[i]] = digits[9 - i];
		}

		int symLen = symbols.length();
		for (int i = 0; i < symLen; i++) {
			(m_encryptMap)[symbols[i]] = symbols[symLen - 1 - i];
		}
	}

	std::optional<UserMessage*> DataStructures::getUserMessage(QString username) {
		LockGuard guard(m_userMessagesLock);
		if (m_userMessages.find(username) == m_userMessages.end()) {
			return std::nullopt;
		}
		else {
			return &(*(m_userMessages[username]));
		}
	}

	std::optional<GroupMessage*> DataStructures::getGroupMessage(QString group_name) {
		LockGuard guard(m_groupMessagesLock);
		if (m_groupMessages.find(group_name) == m_groupMessages.end()) {
			return std::nullopt;
		}
		else {
			return &(*(m_groupMessages[group_name]));
		}
	}

	std::optional<FileUser*> DataStructures::getUserFile(QPushButton* file_button) {
		LockGuard guard(m_userFileLock);
		if (m_userFiles.find(file_button) == m_userFiles.end()) {
			return std::nullopt;
		}
		else {
			return &(m_userFiles[file_button]);
		}
	}

	std::optional<FileGroup*> DataStructures::getGroupFile(QPushButton* file_button) {
		LockGuard guard(m_groupFileLock);
		if (m_groupFiles.find(file_button) == m_groupFiles.end()) {
			return std::nullopt;
		}
		else {
			return &(m_groupFiles[file_button]);
		}
	}

	std::optional<QPushButton*> DataStructures::getUserButton(QString username) {
		LockGuard guard(m_usersLock);
		if (m_users.find(username) == m_users.end()) {
			return std::nullopt;
		}
		else {
			return m_users[username];
		}
	}

	std::optional<QPushButton*> DataStructures::getGroupButton(QString group_name) {
		LockGuard guard(m_groupsLock);
		if (m_groups.find(group_name) == m_groups.end()) {
			return std::nullopt;
		}
		else {
			return m_groups[group_name];
		}
	}

	std::vector<QPushButton*> DataStructures::getListUsers() {
		std::vector<QPushButton*> list_users(m_users.size());
		for (std::size_t i = 0; auto& [name, btn] : m_users) {
			list_users[i] = btn;
			i++;
		}
		return list_users;
	}

	std::vector<QPushButton*> DataStructures::getListGroups() {
		std::vector<QPushButton*> list_group(m_groups.size());
		for (std::size_t i = 0; auto& [name, btn] : m_groups) {
			list_group[i] = btn;
			i++;
		}
		return list_group;
	}

	std::size_t DataStructures::getNumOfGroups() {
		return m_groups.size();
	}

	bool DataStructures::removeUser(QString username) {
		LockGuard guard1(m_usersLock);
		LockGuard guard2(m_userMessagesLock);
		LockGuard guard3(m_userFileLock);
		if (m_users.find(username) == m_users.end()) {
			return false;
		}
		m_users.erase(username);
		m_userMessages.erase(username);
		for (auto& key : m_userToFiles[username]) {
			m_userFiles.erase(key);
		}
		return true;
	}

	bool DataStructures::removeGroup(QString group_name) {
		LockGuard guard1(m_groupsLock);
		LockGuard guard2(m_groupMessagesLock);
		LockGuard guard3(m_groupFileLock);
		if (m_groups.find(group_name) == m_groups.end()) {
			return false;
		}
		m_groups.erase(group_name);
		m_userMessages.erase(group_name);
		for (auto& key : m_groupToFiles[group_name]) {
			m_groupFiles.erase(key);
		}
		return true;
	}

	void DataStructures::encrypt(QString& message) {
		for (qsizetype i = 0; i < message.length(); i++) {
			if (message[i] == ' ') {
				continue;
			}

			message[i] = m_encryptMap[message[i]];
		}
	}

	QString DataStructures::decrypt(const std::string& message) {
		QString message_r = QString::fromStdString(message);
		encrypt(message_r);
		return message_r;
	}
}
