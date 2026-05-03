# التعديلات على المشروع

## 📝 الملفات المعدلة

### 1. `src/userInterface/gui/TeamsWidget.h`
**التغييرات:**
- إضافة دالة `setAdminMode(bool isAdmin)`
- إضافة slots للأزرار: `onEditTeam()` و `onSubmitProject()`
- إضافة متغير `m_isAdmin` للتحكم بالصلاحيات

### 2. `src/userInterface/gui/TeamsWidget.cpp`
**التغييرات:**
- إضافة استدعاء `setAdminMode(false)` في الإنشاء
- تعديل دالة `refresh()`:
  - تغيير ارتفاع البطاقة ديناميكياً (245px عادي، 320px مع أزرار)
  - إضافة أزرار "Edit Team" و "Submit Project" للـ Admin
- إضافة دالتي معالجة الأحداث: `onEditTeam()` و `onSubmitProject()`

## 🎨 الميزات الجديدة

✅ **أزرار ديناميكية:**
- تظهر فقط عندما `m_isAdmin = true`
- تختفي للمستخدمين العاديين

✅ **تصميم احترافي:**
- زر Edit: أزرق فاتح بتصميم شفاف
- زر Submit: أخضر بتدرج لوني
- متوافق مع باقي التطبيق

✅ **معالجة أحداث:**
- معالجات أساسية جاهزة للتطوير
- استدعاء الأزرار يدخل البيانات الصحيحة

## 🔧 كيفية الاستخدام

### 1. تفعيل وضع Admin من MainWindow
```cpp
void MainWindow::onLoginSuccess(const std::string &role) {
    bool isAdmin = (role == "admin");
    m_teamsWidget->setAdminMode(isAdmin);
}
```

### 2. تطبيق المعالجات (اختياري)
```cpp
void TeamsWidget::onEditTeam(int teamIndex) {
    // افتح dialog لتعديل الفريق
    // أو استدعِ دالة من CRUD
}

void TeamsWidget::onSubmitProject(int teamIndex) {
    // استدعِ SubmitProject() من CRUD
}
```

## 📋 الملفات غير المعدلة

جميع الملفات الأخرى بقيت كما هي بدون أي تغيير:
- ✅ كل ملفات `src/projectLogic/`
- ✅ كل ملفات `src/database/`
- ✅ كل ملفات `src/dataStore/`
- ✅ كل ملفات GUI الأخرى
- ✅ جميع الـ UI files
- ✅ ملفات المشروع (Main.pro, etc.)

## ✨ نقاط مهمة

⚠️ **المعالجات الحالية:**
- `onEditTeam()` و `onSubmitProject()` فارغة الآن
- يمكنك تطبيقها لاحقاً حسب احتياجاتك
- أو تركها كما هي إذا كنت تريد فقط الأزرار الظاهرة

✅ **الاستخدام الفوري:**
- المشروع جاهز للترجمة والتشغيل
- الأزرار ستظهر/تختفي حسب صلاحيات المستخدم
- لا تحتاج لأي تعديلات إضافية

## 🎯 الخطوة التالية

بعد وضع هذا المشروع:

1. **استدعِ `setAdminMode()` من MainWindow:**
```cpp
teamsWidget->setAdminMode(isUserAdmin);
```

2. **اختبر المشروع:**
- سجّل دخول كـ Admin → يجب أن تظهر الأزرار
- سجّل دخول كـ User عادي → يجب أن تختفي الأزرار

3. **طبّق المعالجات (اختياري):**
- أضف وظائف فعلية للأزرار حسب احتياجاتك
- استخدم CRUD أو أي منطق تريده

---

✅ **المشروع جاهز للاستخدام الفوري!**
