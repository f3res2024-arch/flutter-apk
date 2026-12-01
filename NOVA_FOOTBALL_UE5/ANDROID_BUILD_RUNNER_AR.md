# إعداد سير عمل APK — NOVA FOOTBALL

## سير العمل المضاف
الملف: `.github/workflows/nova-football-unreal-apk.yml`

يعمل يدويًا من GitHub Actions، ويستدعي Unreal Automation Tool (RunUAT) لبناء Android ثم يتحقق من وجود APK ويرفعه كـ Artifact باسم:

`NOVA-FOOTBALL-Android-APK`

## متطلبات مهمة قبل التشغيل
هذا Workflow لا يستخدم GitHub-hosted ubuntu/windows runner؛ لأن Unreal Engine 5.7 وأدوات Android غير مثبتة تلقائيًا هناك. يجب توفير Windows self-hosted runner متصل بالمستودع ومثبت عليه:

- Unreal Engine 5.7 مع Android platform support.
- Android SDK وAndroid NDK بالإصدارات التي يطلبها Unreal 5.7.
- JDK الذي يطلبه إصدار Unreal المثبت.
- متغيرات البيئة على جهاز الـrunner:
  - `UE_ROOT`: مسار تثبيت Unreal Engine 5.7، مثل `C:\Program Files\Epic Games\UE_5.7`.
  - `ANDROID_HOME` أو `ANDROID_SDK_ROOT`.
  - `JAVA_HOME`.

يجب تسجيل الـrunner بالـlabels التالية حرفيًا:
`self-hosted`, `Windows`, `X64`, `unreal-engine-5.7`, `android-sdk`

## طريقة التشغيل بعد إعداد جهاز البناء
1. افتح تبويب Actions في مستودع GitHub.
2. اختر **NOVA FOOTBALL — Unreal Engine Android APK**.
3. اضغط **Run workflow**.
4. انتظر انتهاء مراحل التحقق والبناء.
5. إذا نجح البناء، افتح تفاصيل التشغيل ثم قسم **Artifacts** ونزّل `NOVA-FOOTBALL-Android-APK`.

## قيود المشروع الحالية
إضافة Workflow لا تعني أن اللعبة أصبحت جاهزة. مشروع Unreal الحالي ما زال يحتاج خريطة ملعب فعلية، أصول Mesh للاعب والكرة، Animation Blueprints، وإعدادات مشروع واختبار داخل Unreal Editor. قد يتوقف البناء عند التحقق أو Compile/Cook حتى تكتمل هذه المتطلبات.

لا يتم نشر APK إذا لم ينتج Unreal ملف APK حقيقيًا. لا توجد حاليًا نتيجة بناء ناجحة مؤكدة.
