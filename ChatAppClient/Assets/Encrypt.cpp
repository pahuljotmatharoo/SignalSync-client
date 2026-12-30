#include "./Assets/Encrypt.h"

const std::unordered_map<QChar, QChar>& Encrypt::getEncryptMap() {
    static const std::unordered_map<QChar, QChar> map = []() {
        std::unordered_map<QChar, QChar> encryptMap;

        QString uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        QString lowercase = "abcdefghijklmnopqrstuvwxyz";
        QString digits = "0123456789";
        QString symbols = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";

        for (int i = 0; i < 26; i++) {
            encryptMap[uppercase[i]] = uppercase[25 - i];
            encryptMap[lowercase[i]] = lowercase[25 - i];
        }

        for (int i = 0; i < 10; i++) {
            encryptMap[digits[i]] = digits[9 - i];
        }

        qsizetype symLen = symbols.length();

        for (qsizetype i = 0; i < symLen; i++) {
            encryptMap[symbols[i]] = symbols[symLen - 1 - i];
        }

        return encryptMap;
        }();

    return map;
}

void Encrypt::encrypt(QString& message) {
    const auto& map = getEncryptMap();

    for (qsizetype i = 0; i < message.length(); i++) {
        auto it = map.find(message[i]);

        if (it != map.end()) {
            message[i] = it->second;
        }
    }
}

QString Encrypt::decrypt(const std::string& message) {
    QString message_r = QString::fromStdString(message);
    encrypt(message_r);
    return message_r;
}