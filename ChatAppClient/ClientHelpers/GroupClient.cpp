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

    void ChattingWindow::downloadGroupFile() {
        QString dir_name = QFileDialog::getExistingDirectory(this, tr("Select a directory"), "/home", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

        QPushButton* btn = qobject_cast<QPushButton*>(sender());

        std::string filename = btn->text().toStdString();
        const std::string& group_name = m_filesGroup[btn].getGroupName();

        m_network.startDownloadFile(filename, group_name, NetworkRequest::FILE_DOWNLOAD_GROUP);

        m_groupFileDownloaded = group_name;

        // Pretty much using Producer-Consumer pattern
        m_fileDownloadStart.release();
        m_fileDownloadDone.acquire();

        if (m_downloaded.downloadFile(btn->text().toStdString(), dir_name.toStdString())) {
            ChatAppClient::sendError("File download successfully!");
        }
        else {
            ChatAppClient::sendError("Unable to download file!");
        }
    }

    void ChattingWindow::addFileButtonToScreenGroup(const std::string filename, const std::string username, const std::string groupname) {
        QPushButton* file_button = createAndStyleFileButton(filename);

        if (m_lastPressedGroup != nullptr && groupname == m_lastPressedGroup->text()) {
            file_button->show();
        }

        m_filesGroup.emplace(file_button, FileGroup(filename, username, groupname));

        connect(file_button, &QPushButton::clicked, this, &ChattingWindow::downloadGroupFile);

        addWidgetToLayout(file_button, Qt::AlignLeft);

        notificationPassGroup(QString::fromStdString(groupname));
    }

    QString ChattingWindow::findNewGroupName() {
        size_t curr_map_size = m_data.getNumOfGroups();
        QString group_name = QString("Group %1").arg(++curr_map_size);

        while (m_data.getGroupButton(group_name) != std::nullopt) {
            group_name = QString("Group %1").arg(++curr_map_size);
        }

        return group_name;
    }

    void ChattingWindow::on_addGroup_clicked() {
        auto [button, name] = createAndStyleGroupButton();

        if (button == nullptr) { return; }

        connect(button, &QPushButton::clicked, this, &ChattingWindow::onGroupClick);

        m_data.addGroup(name.toStdString(), button);

        m_ui->userLayout->addWidget(button, 0, Qt::AlignCenter | Qt::AlignTop);

        if (m_network.sendGroupName(name.toStdString()) == std::nullopt) {
            ChatAppClient::sendError("Cannot add group successfully");
        };
    }

    void ChattingWindow::on_groupChat_clicked() {
        m_ui->addGroup->show();
        m_userOrGroup = GroupB;

        m_ui->currUsers_label->setText("Current Groups");

        hideUsers();
        showGroups();

        if (m_lastPressedUser) {
            m_lastPressedUser->setStyleSheet(m_defaultButtonStylesheet);
            m_lastPressedUser = nullptr;
        }
    }

        
    void ChattingWindow::onGroupClick() {
        QPushButton* clicked_button = qobject_cast<QPushButton*>(sender());

        //if (m_lastPressedGroup == clicked_button) {
        //    return;
        //}

        if (m_lastPressedGroup) {
            m_lastPressedGroup->setStyleSheet(m_defaultButtonStylesheet);
        }

        clicked_button->setStyleSheet(m_pressedButtonStylesheet);

        m_lastPressedGroup = clicked_button;


        removeAllChatItemsFromScreen();

        m_ui->username_label->setText(clicked_button->text());
        m_groupToSend = clicked_button->text();

        displayGroupMessages(m_groupToSend);
    }

    void ChattingWindow::displayGroupMessages(const QString& t_group_name) {
        //GroupMessage& group_messages = *m_groupMessages[t_group_name];

        auto group_messages = m_data.getGroupMessage(t_group_name);
        if (!group_messages) {
            return;
        }

        auto vec_m = group_messages.value()->getMessages();

        for (auto& [group_name, message] : vec_m) {
            displayMessages(*message, t_group_name, GroupB);
        }

        for (auto& [button, group_file] : m_filesGroup) {
            if (QString::fromStdString(group_file.getGroupName()) == t_group_name) { button->show(); }
        }
    }

    void ChattingWindow::notificationPassGroup(const QString& group_from) {
        auto group = m_data.getGroupButton(group_from);
        if (!group) { return; }
        QMetaObject::invokeMethod(this, [=] { this->notificationGroup(group.value()); }, Qt::QueuedConnection);
    }

    void ChattingWindow::notificationGroup(QPushButton* group_button) {
        group_button->setStyleSheet(m_recvNotificationStylesheet);
    }

    QPushButton* ChattingWindow::addGrouptoScreen(const QString group_name) {
        QPushButton* group = createAndStyleButton(group_name);

        //{
        //    LockGuard guard(m_generalSemaphore);
        //    m_Groups.insert(std::make_pair(group_name, group));
        //}

        if (m_userOrGroup == UserB) {
            group->hide();
        }

        m_ui->userLayout->addWidget(group, 0, Qt::AlignCenter | Qt::AlignTop);
        connect(group, &QPushButton::clicked, this, &ChattingWindow::onGroupClick);
        return group;
    }
}