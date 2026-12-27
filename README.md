# Bikini Bottom — Legacy OpenGL | Phase 5 (0.5)

نموذج أولي تعليمي لمدينة كرتونية تفاعلية تحت الماء. الكود الأولي مولد بمساعدة ChatGPT ومصرّح بذلك؛ ليس مشروعاً جاهزاً للتسليم باسم الطالب. وفق ورقة التكليف، يجب أن ينفذ الطلاب تصميم المناطق بأنفسهم، وأن يصرحوا عن الأكواد الخارجية والمولدة بالذكاء الاصطناعي. يجب التحقق مع المدرس من قبول استخدام هذه النواة التعليمية قبل اعتمادها.

## التقنية
C++17، Legacy OpenGL fixed-function، GLU، FreeGLUT (نافذة ومدخلات)، CMake. لا GLSL ولا Unity ولا Modern OpenGL core pipeline. جميع الأشكال في النموذج الأولي مرسومة بالبرمجة؛ لا نماذج جاهزة مستوردة. إكساء الرمال مولد برمجياً، مع Display List للشعاب.

## Windows / VS Code
ثبت CMake وVisual Studio Build Tools مع Desktop development with C++ وvcpkg وGit (إن لم تكن مثبتة). افتح PowerShell من جذر المشروع، واستبدل مسار vcpkg بمسارك الحقيقي. هذه أوامر إعداد مقترحة لم تُختبر على Windows في هذه الجلسة.

```powershell
$env:VCPKG_ROOT = 'C:\vcpkg'
& "$env:VCPKG_ROOT\vcpkg.exe" install freeglut:x64-windows
cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\BikiniBottom.exe
```

على Linux مع الحزم التطويرية: `sudo apt install build-essential cmake freeglut3-dev libglu1-mesa-dev` (قد يختلف اسم حزمة freeglut حسب التوزيعة)، ثم `cmake -S . -B build && cmake --build build && ./build/BikiniBottom`.

## التحكم
| المفتاح | الوظيفة |
|---|---|
| 1 | تجول حر (WASD) |
| 2 | كاميرا دورانية حول المدينة (A/D أو سحب الفأرة) |
| 3 | قيادة الغواصة الصفراء: W/S للأمام والخلف، A/D للدوران، Q/Z للصعود والهبوط |
| زر الفأرة الأيسر + السحب | تدوير الكاميرا |
| E | فتح/إغلاق باب المطعم أو منزل الأناناس أو كشك الملاهي عند الاقتراب في وضع التجول |
| F | تشغيل/إطفاء إنارة المنزل أو المطعم من الداخل |
| G | تشغيل الشواية بالقرب منها |
| H | فتح وإغلاق الثلاجة بالقرب منها |
| C | تشغيل وإطفاء شاشة الكاشير بالقرب منها |
| T | تشغيل/إطفاء شاشة التلفاز من داخل المنزل |
| R | تشغيل حركة الصاروخ الجيبية وإعادة إطلاقه |
| P | إيقاف/تشغيل الملاهي مع حفظ زاوية الحركة |
| L | تشغيل/إيقاف الضوء الثانوي |
| Esc | إغلاق |

## الملفات
- `src/world.hpp`: الحالة والزمن والحركة والتصادم البسيط والرياضيات.
- `src/scene.hpp`, `src/scene.cpp`: النمذجة البرمجية والرسم والإضاءة والشفافية.
- `src/main.cpp`: FreeGLUT والمدخلات وحلقة التطبيق.
- `tests/test_world.cpp`: اختبارات المنطق.
- `tests/render_smoke.cpp`, `src/gl_api.hpp`: مسار فحص GLX مستقل عن FreeGLUT لتشغيل الرسم في بيئة Linux التي لا توفر ترويسات GL التطويرية. تعريفات ABI محدودة مخصصة لهذا الاختبار، وليست بديلاً عن ترويسات المكتبات الرسمية في التطبيق.
- لقطات `preview-*.png` موجودة في الأرشيف المحلي الأصلي ولم تُرفع بعد؛ يمكن إعادة توليد لقطات الرسم باستخدام الاختبار أدناه.
- `docs/STATUS.md`: مطابقة متطلبات المشروع وحالة الإنجاز.
- `THIRD_PARTY_NOTICES.md`: الإفصاح عن المصادر والمساهمات.

## الاختبار المتاح
```sh
cmake -S . -B build-test -DBB_BUILD_APP=OFF
cmake --build build-test
ctest --test-dir build-test --output-on-failure
```
مسار الرسم الفعلي الذي اختُبر هنا (Linux، GLX، Mesa llvmpipe، Xvfb):
```sh
mkdir -p /tmp/bb-preview
g++ -std=c++17 -O2 -DBB_HEADLESS -Isrc src/scene.cpp tests/render_smoke.cpp -l:libGL.so.1 -l:libGLU.so.1 -lX11 -o /tmp/bb-render
xvfb-run -a /tmp/bb-render /tmp/bb-preview
```
لا يتطلب مسار الرسم هذا شيفرات رسومية حديثة. تشغيل تطبيق FreeGLUT التفاعلي نفسه لم يتم في بيئة الاختبار الأصلية لغياب حزم التطوير. لا ملف EXE جاهز في هذه المرحلة.

## V0.2
منزل الأناناس صار مجوفاً وقابلاً للدخول، مع باب انزلاقي، نوافذ شفافة، أثاث، مطبخ مصغر وسرير، وتصادم الجدار والأثاث. في وضع 1 اتجه إلى المنزل عند (-31,-28)، والمدخل في جهة +Z. اختبر المنطق عبر CTest. لا يزال اختبار تطبيق FreeGLUT الفعلي على Windows مطلوباً.

## V0.3
مطعم سلطع برغر: سقف برميلي مكتمل، لافتة هندسية، أرضية مبلطة، زجاج، طاولات ووجبات، كاشير ومطبخ ومغسلة وثلاجة تفتح وشواية تفاعلية. يمكن الدخول من جهة +Z عند (-24,25)، والمرور إلى المطبخ عبر الممر الأيمن. اختبارات التصادم تشمل الأثاث والمعدات، لا كل تفاصيل المدينة.

## V0.4
الملاهي: عجلة دوارة بمقاعد، دوارة بأسماك متحركة، أرجوحة، ممرات خشبية وحدائق مرجان وزهور وقناديل متحركة. كشك تذاكر وتحكم مجوف عند (38,-19)، بمدخل من جهة +Z وباب انزلاقي يعمل بالمفتاح E، وزجاج ومكتب وشاشة تشير إلى حالة الألعاب. المفتاح P يوقف/يستأنف الحركة من زاويتها الحالية. تصادم تقريبي لمناطق الألعاب وجدران الكشك والمكتب. لا تزال قيادة/ركوب الألعاب من منظور خاص والتصادم مع الزينة خارج نطاق هذه المرحلة.

## V0.5
الميناء: رصيف ومركبات بحرية وغرفة مراقبة مفروشة قابلة للدخول من جهة +Z عند (11,7.8)، وغواصة صفراء قابلة للقيادة من منظور المقعد الداخلي. اضغط 3 من أي مكان، ثم W/S للحركة وA/D للدوران وQ/Z للصعود والهبوط؛ اضغط 1 أو 2 للخروج من منظور القيادة. التصادم البحري تقريبي في المستوى الأفقي، وتبقى الغواصة ضمن حدود الميناء. عدادات المقصورة تستجيب للسرعة. لا تزال المقصورة والواجهات بحاجة إلى تحسين بصري، والنافذة الأمامية فتحة رؤية دون زجاج.

### تشغيل Windows عبر VS Code (PowerShell)
ثبت Visual Studio Build Tools مع Desktop development with C++ وWindows SDK وCMake وGit. إذا لم يكن vcpkg مثبتاً:
```powershell
cd $HOME
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```
ثم من مجلد المشروع (عد إليه قبل الأوامر التالية):
```powershell
$env:VCPKG_ROOT = "$HOME\vcpkg"
& "$env:VCPKG_ROOT\vcpkg.exe" install freeglut:x64-windows
cmake -S . -B build-win -A x64 -DBB_BUILD_APP=ON "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build-win --config Release
ctest --test-dir build-win -C Release --output-on-failure
.\build-win\Release\BikiniBottom.exe
```
أعد استخدام المسار الصحيح إن كان vcpkg مثبتاً في مكان آخر. عند التحديث أغلق التطبيق ثم نفذ git pull origin main وأعد البناء والتشغيل. هذه الأوامر لم تختبر على Windows بعد.
