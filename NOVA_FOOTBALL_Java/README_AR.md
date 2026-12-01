# NOVA FOOTBALL — Java Android Prototype

نسخة أولية قابلة للبناء كلعبة Android أصلية باستخدام Java وAndroid Gradle Plugin.

## المزايا الحالية
- ملعب كرة قدم أفقي مرسوم باستخدام Android Canvas.
- تحكم لمس للاعب وزر تسديد.
- فريقان ونتيجة ومؤقت مباراة.
- حركة مبدئية للاعبي الخصم واحتكاك بالكرة.

## البناء
يتطلب JDK 17 وAndroid SDK Platform 35 وBuild Tools 35.0.0 وGradle 8.11.1.

الأمر: `gradle --no-daemon :app:assembleDebug`

الناتج: `app/build/outputs/apk/debug/app-debug.apk`.

هذه نسخة Prototype وليست لعبة ثلاثية الأبعاد أو إصدارًا تجاريًا مكتملًا.
