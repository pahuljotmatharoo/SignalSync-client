#pragma comment(lib, "Ws2_32.lib")
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <QHBoxLayout>
#include <qscrollbar.h>
#include <qlayout.h>
#include <qtimer.h>
#include <QMessageBox>
#include <QFileDialog>
#include <fstream>
#include <cstdlib>
#include "ChattingWindow.h"
#include "ui_ChattingWindow.h"

namespace SignalSync {

    const std::string RED_HEX = "#ff6b6b";

    void ChattingWindow::displayUserMessages(const QString& t_user_name) {
        auto user_messages = m_data.getUserMessage(t_user_name);
        if (user_messages) {
            displayMessages(*user_messages.value(), t_user_name, UserB);

            displayFileButtons(t_user_name);
        }
    }

    void ChattingWindow::displayMessages(UserMessage& t_messages, const QString& user_or_group_name, bool user_or_group) {
        auto& vec = t_messages.getMessages();

        for (int i{ 0 }; i < vec.size(); i++) {
            if (vec[i].first == CURR_USER) {
                sendMessageToScreenSend(decrypt(vec[i].second.toStdString())); // need to decrypt local message
            }
            else {
                sendMessageToScreenRecv(vec[i].second, user_or_group_name, user_or_group);
            }
        }
    }

    void ChattingWindow::downloadUserFile() {
        QString dirName = QFileDialog::getExistingDirectory(this, tr("Select a directory"), "/home", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

        QPushButton* btn = qobject_cast<QPushButton*>(sender());
        const std::string filename = btn->text().toStdString();
        const std::string& username = m_filesUsers[btn].getUsername();

        m_network.startDownloadFile(filename, username, NetworkRequest::FILE_DOWNLOAD_USER);

        // Pretty much using Producer-Consumer pattern
        m_fileDownloadStart.release();
        m_fileDownloadDone.acquire();

        if (m_downloaded.downloadFile(btn->text().toStdString(), dirName.toStdString())) {
            ChatAppClient::sendError("File download successfully!");
        }
        else {
            ChatAppClient::sendError("Unable to download file!");
        }
    }

    void ChattingWindow::addFileButtonToScreenUser(const std::string filename, const std::string username) {
        QPushButton* file_button = createAndStyleFileButton(filename);

        if (m_lastPressedUser != nullptr && QString::fromStdString(username) == m_lastPressedUser->text()) {
            file_button->show();
        }

        m_filesUsers.emplace(file_button, FileUser(filename, username));

        connect(file_button, &QPushButton::clicked, this, &ChattingWindow::downloadUserFile);

        addWidgetToLayout(file_button, Qt::AlignLeft);

        notificationPassUser(QString::fromStdString(username));
    }

    void ChattingWindow::on_userList_clicked() {
        m_ui->addGroup->hide();
        m_userOrGroup = UserB;

        m_ui->currUsers_label->setText("Current Users");

        hideGroups();
        showUsers();

        if (m_lastPressedGroup) {
            m_lastPressedGroup->setStyleSheet(m_defaultButtonStylesheet);
            m_lastPressedGroup = nullptr;
        }
    }

    void ChattingWindow::onUserClick() {
        QPushButton* clickedButton = qobject_cast<QPushButton*>(sender());

        if (m_lastPressedUser == clickedButton) {
            return;
        }

        if (m_lastPressedUser) {
            m_lastPressedUser->setStyleSheet(m_defaultButtonStylesheet);
        }

        QColor color = clickedButton->palette().color(QPalette::Button);
        QString hex = color.name();

        if (hex == RED_HEX) {
            m_network.sendRead(clickedButton->text().toStdString());
        }

        clickedButton->setStyleSheet(m_pressedButtonStylesheet);
        m_lastPressedUser = clickedButton;

        removeAllChatItemsFromScreen();

        m_ui->username_label->setText(clickedButton->text());
        m_usernameToSend = clickedButton->text();

        displayUserMessages(m_usernameToSend);
    }

    void ChattingWindow::notificationPassUser(const QString user_from) {
        auto user = m_data.getUserButton(user_from);
        if (!user) { return; }
        else if (m_lastPressedGroup == user.value()) {
            m_network.sendRead(user_from.toStdString());
        }
        else {
            QMetaObject::invokeMethod(this, [=] { this->notificationUser(user.value()); }, Qt::QueuedConnection);
        }
    }

    void ChattingWindow::notificationUser(QPushButton* user_btn) {
        user_btn->setStyleSheet(m_recvNotificationStylesheet);
    }

    void ChattingWindow::removeUserfromScreen(QPushButton* btn) {
        if (m_lastPressedUser == btn) {
            m_lastPressedUser = nullptr;
            removeAllChatItemsFromScreen();
            m_ui->username_label->setText("Select a User to talk to!");
        }
        m_ui->userLayout->removeWidget(btn);
        btn->hide();
        btn->deleteLater();
        btn = nullptr;

        //LockGuard guard(m_generalSemaphore);
        //if ((m_Users)[user]) {
        //    if (m_lastPressedUser == (m_Users)[user]) {
        //        m_lastPressedUser = nullptr;
        //        removeAllChatItemsFromScreen();
        //        m_ui->username_label->setText("Select a User to talk to!");
        //    }
        //    m_ui->userLayout->removeWidget((m_Users)[user]);
        //    (m_Users)[user]->hide();
        //    (m_Users)[user]->deleteLater();
        //    (m_Users)[user] = nullptr;
        //    m_Users.erase(user);
        //    m_messages.erase(user);
        //}
    }

    QPushButton* ChattingWindow::sendUserToScreen(const QString username) {
        QPushButton* user = createAndStyleButton(username);

        if (username == m_selfUsername) {
            user->setText("You:" + username);
        }
        else {
            user->setText(username);
        }

        if (m_userOrGroup == GroupB) {
            user->hide();
        }

        m_ui->userLayout->addWidget(user, 0, Qt::AlignCenter | Qt::AlignTop);

        connect(user, &QPushButton::clicked, this, &ChattingWindow::onUserClick);
        return user;
    }
}