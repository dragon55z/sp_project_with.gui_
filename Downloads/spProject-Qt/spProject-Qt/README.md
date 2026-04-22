# spProject — Qt GUI Version

## متطلبات البناء
- Qt 5.15 أو Qt 6.x
- Qt Creator أو qmake
- C++17 compiler (MSVC / GCC / Clang)

## طريقة الفتح في Qt Creator
1. افتح Qt Creator
2. File → Open File or Project
3. اختر ملف `spProject.pro`
4. اضغط Configure Project
5. اضغط Build (Ctrl+B)
6. اضغط Run (Ctrl+R)

## ملاحظة على مسارات الداتا
الملف `src/config/config.hpp` بيستخدم الـ macro الآتي لتحديد مسار ملفات البيانات:
```
DATA_PATH = $$PWD/dataFiles/
```
يعني المجلد `dataFiles/` لازم يكون جنب ملف `spProject.pro` — وده موجود بالفعل.

## بيانات الأدمن للدخول
| Username | Password  |
|----------|-----------|
| admin1   | admin123  |
| admin2   | admin456  |

## هيكل المشروع
```
spProject-Qt/
├── spProject.pro          ← ملف المشروع الرئيسي
├── resources.qrc
├── dataFiles/             ← ملفات البيانات
│   ├── admins.txt
│   ├── teams.txt
│   ├── judges.txt
│   └── evaluations.txt
└── src/
    ├── main.cpp
    ├── gui/               ← ملفات الـ GUI (جديدة)
    │   ├── MainWindow.h/cpp
    │   ├── LoginDialog.h/cpp
    │   ├── DashboardWidget.h/cpp
    │   ├── TeamsWidget.h/cpp
    │   ├── JudgesWidget.h/cpp
    │   ├── EvaluationsWidget.h/cpp
    │   ├── RegisterTeamWidget.h/cpp
    │   └── AddEvaluationWidget.h/cpp
    ├── config/
    ├── dataStore/
    ├── database/
    ├── projectLogic/      ← تم إصلاح باج الـ login هنا
    └── utils/
```
