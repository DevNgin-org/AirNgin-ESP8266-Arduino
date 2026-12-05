# توضیح خط‌به‌خط مثال‌ها

[راهنمای شروع](../README.fa.md)

## ManagedLED

[بازکردن کد مثال](../examples/ManagedLED/ManagedLED.ino)

| سطر | عملکرد |
|---|---|
| [1](../examples/ManagedLED/ManagedLED.ino#L1) | کتابخانه و نوع‌های موردنیاز برای فرمان و وای‌فای را وارد می‌کند. |
| [3](../examples/ManagedLED/ManagedLED.ino#L3) | یک کلاینت مشترک برای تمام عمر برنامه می‌سازد. |
| [4](../examples/ManagedLED/ManagedLED.ino#L4) | سریال ۱۴ نویسه‌ای ثبت‌شدهٔ همین برد را در نسخهٔ محلی وارد کنید. |
| [5](../examples/ManagedLED/ManagedLED.ino#L5) | چهار نویسهٔ اول همان سریال را به‌عنوان کد تولیدکننده وارد کنید. |
| [6](../examples/ManagedLED/ManagedLED.ino#L6) | رمز شبکهٔ موقت مورد انتظار فرایند جفت‌سازی محصول را وارد کنید (۸ تا ۶۳ نویسه). |
| [8](../examples/ManagedLED/ManagedLED.ino#L8) | فرمان بازشده و شیء پاسخ را می‌گیرد. کلید پاسخ ابتدا برابر کلید فرمان است. |
| [9](../examples/ManagedLED/ManagedLED.ino#L9) | فقط ch1 با مقدار دقیق on یا off را می‌پذیرد. بازگشت false ارسال پاسخ خودکار را متوقف می‌کند. |
| [10](../examples/ManagedLED/ManagedLED.ino#L10) | برای روشن‌کردن LED فعال‌پایین، پایه را LOW و برای خاموش‌کردن HIGH می‌کند. |
| [11](../examples/ManagedLED/ManagedLED.ino#L11) | سطح پایه را دوباره می‌خواند و وضعیت متناظر را در پاسخ می‌گذارد. |
| [12](../examples/ManagedLED/ManagedLED.ino#L12) | مقدار دریافتی و نتیجهٔ خواندن پایه را روی USB چاپ می‌کند. |
| [13–14](../examples/ManagedLED/ManagedLED.ino#L13) | با true به کتابخانه می‌گوید پس از خروج از تابع پاسخ را منتشر کند. |
| [16–18](../examples/ManagedLED/ManagedLED.ino#L16) | با رسیدن تأیید QoS 1 از بروکر، PUBACK و در صورت شکست unconfirmed چاپ می‌شود. |
| [20–23](../examples/ManagedLED/ManagedLED.ino#L20) | بافر ۱۰۲۴ بایتی، تعداد بایت‌های خوانده‌شده و نشانگر سرریز را بین فراخوانی‌ها نگه می‌دارد. |
| [24–26](../examples/ManagedLED/ManagedLED.ino#L24) | بایت‌های حاضر را بدون انتظار می‌خواند و CR را برای سازگاری با ترمینال‌های CRLF کنار می‌گذارد. |
| [27–31](../examples/ManagedLED/ManagedLED.ino#L27) | تا LF بایت‌ها را جمع می‌کند؛ یک بایت برای پایان رشته کنار می‌گذارد و طول اضافی را علامت می‌زند. |
| [32–34](../examples/ManagedLED/ManagedLED.ino#L32) | رشته را می‌بندد. ورودی بلند را رد می‌کند و با فرمان p پنجرهٔ جفت‌سازی را باز می‌کند. |
| [35–36](../examples/ManagedLED/ManagedLED.ino#L35) | با status، وضعیت وای‌فای، وجود تنظیمات ذخیره‌شده و آمادگی دریافت فرمان را چاپ می‌کند. |
| [37–38](../examples/ManagedLED/ManagedLED.ino#L37) | خط JSON را برای اعتبارسنجی و ثبت به کتابخانه می‌دهد و نتیجهٔ ذخیره را چاپ می‌کند. |
| [39–43](../examples/ManagedLED/ManagedLED.ino#L39) | بایت‌های مصرف‌شده را پاک می‌کند و طول و نشانگر سرریز را برای خط بعدی بازنشانی می‌کند. |
| [45–46](../examples/ManagedLED/ManagedLED.ino#L45) | هنگام راه‌اندازی، پورت سریال را با سرعت ۱۱۵۲۰۰ باز می‌کند. |
| [47–48](../examples/ManagedLED/ManagedLED.ino#L47) | پایهٔ LED را خروجی می‌کند و برد با چراغ خاموش شروع می‌کند. |
| [49](../examples/ManagedLED/ManagedLED.ino#L49) | تابعی را ثبت می‌کند که نتیجهٔ هر پاسخ خودکار را چاپ می‌کند. |
| [50–52](../examples/ManagedLED/ManagedLED.ino#L50) | وای‌فای مدیریت‌شده را با هویت برد و تابع فرمان شروع می‌کند و خطای راه‌اندازی را نمایش می‌دهد. |
| [54–56](../examples/ManagedLED/ManagedLED.ino#L54) | ورودی USB، رخدادهای شبکه، فرمان‌ها و پاسخ‌ها را در هر دور پردازش می‌کند. |
| [57–58](../examples/ManagedLED/ManagedLED.ino#L57) | وضعیت قبلی را نگه می‌دارد و حالت فعلی تنظیم یا اتصال MQTT را تعیین می‌کند. |
| [59–62](../examples/ManagedLED/ManagedLED.ino#L59) | فقط تغییر حالت را چاپ می‌کند تا فرمان‌ها بین پیام‌های تکراری گم نشوند. |
| [63–64](../examples/ManagedLED/ManagedLED.ino#L63) | بین دو دور، فرصت اجرا به وای‌فای و وظایف سیستمی برد می‌دهد. |

## DirectNetwork

[بازکردن کد مثال](../examples/DirectNetwork/DirectNetwork.ino)

| سطر | عملکرد |
|---|---|
| [1](../examples/DirectNetwork/DirectNetwork.ino#L1) | کتابخانه و نوع‌های موردنیاز برای فرمان و وای‌فای را وارد می‌کند. |
| [3](../examples/DirectNetwork/DirectNetwork.ino#L3) | یک کلاینت مشترک برای تمام عمر برنامه می‌سازد. |
| [4](../examples/DirectNetwork/DirectNetwork.ino#L4) | سریال ۱۴ نویسه‌ای ثبت‌شدهٔ همین برد را در نسخهٔ محلی وارد کنید. |
| [5](../examples/DirectNetwork/DirectNetwork.ino#L5) | چهار نویسهٔ اول همان سریال را به‌عنوان کد تولیدکننده وارد کنید. |
| [6–7](../examples/DirectNetwork/DirectNetwork.ino#L6) | نام و رمز شبکه‌ای را که برد باید به آن وصل شود در نسخهٔ محلی تنظیم کنید. |
| [8](../examples/DirectNetwork/DirectNetwork.ino#L8) | زمان آخرین گزارش را برحسب میلی‌ثانیه نگه می‌دارد. |
| [10–12](../examples/DirectNetwork/DirectNetwork.ino#L10) | سریال را باز می‌کند و ذخیرهٔ خودکار اطلاعات وای‌فای این مثال را در پشتهٔ Arduino غیرفعال می‌کند. |
| [13–15](../examples/DirectNetwork/DirectNetwork.ino#L13) | حالت ایستگاه را انتخاب می‌کند، اتصال مجدد را فعال می‌کند و به شبکه وصل می‌شود. |
| [16–18](../examples/DirectNetwork/DirectNetwork.ino#L16) | کلاینت Direct را راه می‌اندازد. پس از اتصال شبکه، کتابخانه برد را با mDNS معرفی می‌کند. |
| [20–22](../examples/DirectNetwork/DirectNetwork.ino#L20) | با p تنظیمات را دوباره باز می‌کند و در هر دور به کتابخانه فرصت پردازش می‌دهد. |
| [23–24](../examples/DirectNetwork/DirectNetwork.ino#L23) | بعد از آمادگی MQTT، هر ۳۰ ثانیه ارسال یک گزارش را آغاز می‌کند. |
| [25–26](../examples/DirectNetwork/DirectNetwork.ino#L25) | ثانیه‌های سپری‌شده را در یک بافر محدود به متن ده‌دهی تبدیل می‌کند. |
| [27–28](../examples/DirectNetwork/DirectNetwork.ino#L27) | مقدار uptime_seconds را می‌فرستد و شکست دریافت تأیید را چاپ می‌کند. |
| [29–30](../examples/DirectNetwork/DirectNetwork.ino#L29) | به پردازش شبکه در پس‌زمینه فرصت می‌دهد. |

## EncryptedTelemetry

[بازکردن کد مثال](../examples/EncryptedTelemetry/EncryptedTelemetry.ino)

| سطر | عملکرد |
|---|---|
| [1](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L1) | کتابخانه و نوع‌های موردنیاز برای فرمان و وای‌فای را وارد می‌کند. |
| [3](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L3) | یک کلاینت مشترک برای تمام عمر برنامه می‌سازد. |
| [4](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L4) | سریال ۱۴ نویسه‌ای ثبت‌شدهٔ همین برد را در نسخهٔ محلی وارد کنید. |
| [5](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L5) | چهار نویسهٔ اول همان سریال را به‌عنوان کد تولیدکننده وارد کنید. |
| [6](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L6) | رمز شبکهٔ موقت مورد انتظار فرایند جفت‌سازی محصول را وارد کنید (۸ تا ۶۳ نویسه). |
| [7](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L7) | زمان آخرین نمونهٔ قدرت سیگنال را نگه می‌دارد. |
| [9–11](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L9) | سریال را باز می‌کند. پیش از جفت‌سازی، لایهٔ دو باید برای ابزار فعال باشد. |
| [12–14](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L12) | حالت مدیریت‌شده را با رمزنگاری فعال و بدون تابع فرمان شروع می‌کند و خطای راه‌اندازی را نشان می‌دهد. |
| [16–18](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L16) | فرمان p، شبکه و نشست رمزنگاری‌شده را پردازش می‌کند. |
| [19–20](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L19) | پس از ۳۰ ثانیه، اگر نشست آماده است نمونهٔ بعدی را می‌گیرد. |
| [21–22](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L21) | قدرت سیگنال وای‌فای را به dBm می‌خواند و عدد علامت‌دار را به متن تبدیل می‌کند. |
| [23–24](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L23) | مقدار wifi_rssi را روی تاپیک رمزنگاری‌شدهٔ ابزار می‌فرستد و شکست ارسال را گزارش می‌کند. |
| [25–26](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L25) | برای وظایف پس‌زمینهٔ برد زمان آزاد می‌گذارد. |

## TimeAndNotification

[بازکردن کد مثال](../examples/TimeAndNotification/TimeAndNotification.ino)

| سطر | عملکرد |
|---|---|
| [1](../examples/TimeAndNotification/TimeAndNotification.ino#L1) | کتابخانه و نوع‌های موردنیاز برای فرمان و وای‌فای را وارد می‌کند. |
| [3](../examples/TimeAndNotification/TimeAndNotification.ino#L3) | یک کلاینت مشترک برای تمام عمر برنامه می‌سازد. |
| [4](../examples/TimeAndNotification/TimeAndNotification.ino#L4) | سریال ۱۴ نویسه‌ای ثبت‌شدهٔ همین برد را در نسخهٔ محلی وارد کنید. |
| [5](../examples/TimeAndNotification/TimeAndNotification.ino#L5) | چهار نویسهٔ اول همان سریال را به‌عنوان کد تولیدکننده وارد کنید. |
| [6](../examples/TimeAndNotification/TimeAndNotification.ino#L6) | رمز شبکهٔ موقت مورد انتظار فرایند جفت‌سازی محصول را وارد کنید (۸ تا ۶۳ نویسه). |
| [7](../examples/TimeAndNotification/TimeAndNotification.ino#L7) | ابتدا هیچ بستهٔ زمانی به‌عنوان چاپ‌شده ثبت نشده است. |
| [9–11](../examples/TimeAndNotification/TimeAndNotification.ino#L9) | سریال و وای‌فای مدیریت‌شده را راه می‌اندازد. |
| [12–14](../examples/TimeAndNotification/TimeAndNotification.ino#L12) | پس از راه‌اندازی، اشتراک زمان تهران را درخواست می‌کند و در صورت شکست خطا می‌دهد. |
| [16–19](../examples/TimeAndNotification/TimeAndNotification.ino#L16) | یک نویسه از سریال می‌خواند. p پنجرهٔ تنظیم را باز می‌کند. |
| [20–23](../examples/TimeAndNotification/TimeAndNotification.ino#L20) | در حالت آماده، n کد نمونهٔ demo را به مرکز پروژه می‌فرستد و نتیجه را نشان می‌دهد. |
| [24–25](../examples/TimeAndNotification/TimeAndNotification.ino#L24) | اشتراک‌ها را پردازش و ساختار خروجی آخرین زمان را آماده می‌کند. |
| [26–27](../examples/TimeAndNotification/TimeAndNotification.ino#L26) | زمان محلی دریافت را مقایسه می‌کند تا هر بسته فقط یک‌بار نمایش داده شود. |
| [28–30](../examples/TimeAndNotification/TimeAndNotification.ino#L28) | تاریخ و ساعت را با همان فیلدهای دریافتی از سرویس چاپ می‌کند. |
| [31–32](../examples/TimeAndNotification/TimeAndNotification.ino#L31) | به پشتهٔ وای‌فای فرصت اجرا می‌دهد. |

## AnalyzerText

[بازکردن کد مثال](../examples/AnalyzerText/AnalyzerText.ino)

| سطر | عملکرد |
|---|---|
| [1](../examples/AnalyzerText/AnalyzerText.ino#L1) | کتابخانه و نوع‌های موردنیاز برای فرمان و وای‌فای را وارد می‌کند. |
| [3](../examples/AnalyzerText/AnalyzerText.ino#L3) | یک کلاینت مشترک برای تمام عمر برنامه می‌سازد. |
| [4](../examples/AnalyzerText/AnalyzerText.ino#L4) | سریال ۱۴ نویسه‌ای ثبت‌شدهٔ همین برد را در نسخهٔ محلی وارد کنید. |
| [5](../examples/AnalyzerText/AnalyzerText.ino#L5) | چهار نویسهٔ اول همان سریال را به‌عنوان کد تولیدکننده وارد کنید. |
| [6](../examples/AnalyzerText/AnalyzerText.ino#L6) | رمز شبکهٔ موقت مورد انتظار فرایند جفت‌سازی محصول را وارد کنید (۸ تا ۶۳ نویسه). |
| [8–9](../examples/AnalyzerText/AnalyzerText.ino#L8) | تنها پیام‌هایی را می‌پذیرد که رمزگشا با کلید command تحویل می‌دهد. |
| [10–12](../examples/AnalyzerText/AnalyzerText.ino#L10) | دو متن آزمایشی LIGHT_ON و LIGHT_OFF را به سطح پایه تبدیل می‌کند و سایر مقادیر را رد می‌کند. |
| [13](../examples/AnalyzerText/AnalyzerText.ino#L13) | پاسخ Analyzer را از سطح واقعی پایه می‌سازد. |
| [14](../examples/AnalyzerText/AnalyzerText.ino#L14) | متن کامل پاسخ سفارشی را می‌فرستد و نتیجهٔ QoS 1 را چاپ می‌کند. |
| [15–16](../examples/AnalyzerText/AnalyzerText.ino#L15) | چون ارسال پاسخ سفارشی انجام شده، با false از فرستادن پاسخ خودکار دوم جلوگیری می‌کند. |
| [18–21](../examples/AnalyzerText/AnalyzerText.ino#L18) | سریال را باز و پایه را خروجی می‌کند و هنگام راه‌اندازی چراغ را خاموش می‌گذارد. |
| [22–24](../examples/AnalyzerText/AnalyzerText.ino#L22) | وای‌فای مدیریت‌شده را با تابع فرمان سفارشی شروع و نتیجه را بررسی می‌کند. |
| [26–30](../examples/AnalyzerText/AnalyzerText.ino#L26) | فرمان p را می‌پذیرد، شبکه را پردازش می‌کند و در هر دور به سیستم فرصت اجرا می‌دهد. |
