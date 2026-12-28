# فهرس تعديل الكود — V1.0
في VS Code اضغط Ctrl+Shift+F للبحث في المشروع عن العلامة الإنجليزية، أو Ctrl+P لفتح اسم الملف. التعليقات العربية تشرح الغرض، ولا تثبت أن الطالب كتب الشفرة بنفسه.

| ما تريد تعديله | الملف | علامة البحث |
|---|---|---|
| مسار الصاروخ وسرعته | src/world.hpp | ROCKET_PATH |
| شكل الصاروخ والمنصة | src/scene.cpp | ROCKET_DRAW |
| زر الإطلاق | src/controls.hpp | ROCKET |
| سرعة المشي | src/controls.hpp | MOVEMENT |
| سرعة الغواصة والتسارع والدوران والصعود | src/harbor_layout.hpp | SUB_SPEED |
| نطاق الغواصة والارتفاع | src/harbor_layout.hpp | SUB_LIMITS |
| حواجز المباني أمام الغواصة | src/city_navigation.hpp | AIR_VOLUMES |
| تصادم اللاعب | src/world.hpp | PLAYER_COLLISION |
| تصادم الزوايا والعوائق | src/collision.hpp | DISK_BOX / SCENERY_COLLISION |
| ارتفاع الأرضيات | src/collision.hpp | FLOOR |
| مسار القارب | src/world.hpp | PATROL |
| الأبواب | src/controls.hpp / src/interaction.hpp | DOORS / SAFE_DOOR |
| الأبواب المنزلقة | src/collision.hpp | SAFE_SLIDE |
| الإضاءة | src/controls.hpp / src/scene.cpp | LIGHTS / RENDER_FRAME |
| الكاشير والمبيعات | src/controls.hpp / src/restaurant_render.inc | REGISTER / CASH_DISPLAY |
| الثلاجة والشواية | src/controls.hpp / src/restaurant_render.inc | KITCHEN / KITCHEN_DRAW |
| الستائر | src/restaurant_render.inc | CURTAINS |
| الأناناس والأثاث | src/home_render.inc | HOME_SHAPE / HOME_INTERIOR |
| المرآة | src/mirror_render.inc | MIRROR |
| عجلة الملاهي | src/park_render.inc | WHEEL |
| الدوارة والأرجوحة | src/park_render.inc | CAROUSEL / SWING |
| المقصورة والأرصفة | src/harbor_render.inc | COCKPIT / HARBOR_DRAW |
| التحكم بالفأرة | src/controls.hpp | MOUSE |
| تقريب الكاميرا | src/interaction.hpp | ORBIT |
| التضاريس والخندق | src/terrain.hpp | TERRAIN_HEIGHT |
| الزجاج والخامات | src/scene.cpp | GLASS / MATERIALS |
| أصوات الأحداث | src/audio_events.hpp | AUDIO_EVENTS |
| توليد الصوت | src/audio_mixer.hpp | SOUND_SYNTH |
| إخراج الصوت | src/audio.cpp | AUDIO_OUTPUT |

## أمثلة تدريبية للمناقشة
- سرعة الصاروخ: افتح world.hpp وابحث عن ROCKET_PATH. المعامل 3.5 يمثل سرعة الارتفاع، و2.5 سعة التذبذب. عند تغيير مدة الرحلة، راجع حد الزمن في rocket وState::update مع الاختبار.
- سرعة الغواصة: ابحث عن SUB_SPEED. target=throttle*5 يحدد السرعة المطلوبة، و4*dt يحدد تغيرها تدريجيا. عند تعديلها راجع اختبارات الميناء والطيران.
- اللون: ابحث عن دالة رسم العنصر وغير Color أو اسم اللون. box يستخدم الأبعاد الكاملة، وell أنصاف المحاور.
- عند تغيير موضع أو حجم مبنى: عدل الرسم وملف Layout وcity_navigation.hpp حتى لا تنفصل الحدود الفيزيائية عن الشكل.
- بعد كل تعديل شغل cmake --build build-win --config Release ثم ctest --test-dir build-win -C Release --output-on-failure.

## مسار التنفيذ
main.cpp يستقبل أحداث FreeGLUT ثم Controls::set وControls::advance. تحتفظ State بالحالة. دالة Scene::draw تقرأ الحالة، وAmbientAudio::update يحول تغيراتها إلى مؤثرات صوتية. هندسة المناطق موزعة على ملفات render.inc.

## المكتبات والإفصاح
OpenGL وGLU وFreeGLUT وWinMM مكتبات حقيقية، وCMake/vcpkg أدوات البناء. أما تفاصيل المشروع والمنطق والتعليقات فهي مساعدة ذكاء اصطناعي موثقة، وليست شفرة طلابية لمجرد استخدام المكتبات.
