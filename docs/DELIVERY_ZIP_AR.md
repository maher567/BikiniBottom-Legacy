# إنشاء ملف ZIP للتسليم
## الطريقة الأولى: GitHub Actions
افتح Actions واختر أحدث تشغيل ناجح للالتزام المطلوب، ثم Artifacts ثم v1-delivery. يحتوي التنزيل على ZIP الحزمة. فك الغلاف الخارجي إن وجد وأرسل ملف BikiniBottom-V1.0-<commit>.zip.

## الطريقة الثانية: VS Code على Windows
أغلق نافذة التطبيق. افتح طرفية PowerShell في جذر المشروع، ونزّل v1-current-evidence.zip من تشغيل Actions لنفس الالتزام وضعه في Downloads، ثم:
~~~powershell
git pull origin main
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\package-windows.ps1 -EvidenceZip "$HOME\Downloads\v1-current-evidence.zip"
~~~
ينفذ السكربت البناء والاختبارات ويجمع الملفات. يكتب ZIP على سطح المكتب مع بصمة SHA-256. لا يحذف ملفات المشروع. يرفض التعديلات المتتبعة غير الملتزم بها أو الأدلة من التزام مختلف، ويفشل إذا لم يجد FreeGLUT DLL أو تراخيصها. لا يضم مجلد build-win أو .git. خيار AllowMissingEvidence ينتج حزمة ناقصة بلا التقرير العربي المصور ولا ينبغي استخدامه كتسليم كامل.

## تشغيل الحزمة على جهاز آخر
فك الضغط كاملا، ثم START.cmd أو Run\BikiniBottom.exe. Windows x64 وتعريف رسوم يدعم OpenGL مطلوبان. إن كانت مكتبة MSVCP140.dll أو VCRUNTIME140.dll غير موجودة، ثبت Microsoft Visual C++ Redistributable x64 من الرابط الرسمي الموجود في WINDOWS_RUNTIME.txt. لا يحتاج المستلم Visual Studio أو CMake أو vcpkg لتشغيل EXE. لإعادة بناء المصدر يحتاج أدوات التطوير والمكتبات المذكورة في README.

## المحتويات
- src/ وtests/ وCMakeLists.txt والمستندات وملفات السكربت.
- Run/ ويحتوي EXE وDLLs التابعة للبناء؛ licenses/ تراخيص vcpkg.
- docs/FINAL_REPORT.pdf التقرير التقني وdocs/FINAL_REPORT_AR.pdf التقرير العربي المصور.
- screenshots/final/ صور المحرك مع الالتزام الذي ولدت منه.
- START.cmd وPACKAGE_INFO.txt وWINDOWS_RUNTIME.txt.

ملف الفيديو الحقيقي حتى خمس دقائق وسجل مساهمات الطلاب وموافقة الأستاذ يضافون بعد إنجازهم فعليا. الحزمة التقنية لا تعني القبول الأكاديمي، ولا يجوز إخفاء مصدر الكود أو الادعاء بأنه مكتوب بالكامل من الطالب.
