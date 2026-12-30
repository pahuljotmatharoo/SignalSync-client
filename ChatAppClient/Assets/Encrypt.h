#pragma once
#include <unordered_map>
#include <qchar.h>
#include <qstring.h>

class Encrypt {
private:
    static const std::unordered_map<QChar, QChar>& getEncryptMap();

public:
    static void encrypt(QString& message);
    static QString decrypt(const std::string& message);
};