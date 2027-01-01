\# LabTerm beta



FFmpeg ve ADB tarzı komut satırı mantığıyla çalışan \*\*LabTerm beta\*\* terminal aracı (`labterm.exe`) ve çekirdek kütüphanesi (`labterm.dll`).



\## Klasör Yapısı



```text

LabTerm/

├── bin/

│   ├── labterm.exe

│   └── labterm.dll

├── include/

│   └── labterm.h

├── src/

│   ├── main.cpp

│   └── labterm\_dll.cpp

└── README.md

```



\## Manuel Kurulum (Windows)



Kurulum \*\*manuel\*\* olarak yapılır. Önerilen hedef konum \*\*`C:\\cmdpack\\LabTerm\\bin`\*\* dizinidir.



1\. `C:\\` sürücüsüne girin ve \*\*`cmdpack`\*\* klasörü oluşturun (`C:\\cmdpack`).

2\. `LabTerm` klasörünü `C:\\cmdpack` içine taşıyın (`C:\\cmdpack\\LabTerm`).

3\. `C:\\cmdpack\\LabTerm\\bin` klasörüne girin ve adres çubuğundan \*\*`C:\\cmdpack\\LabTerm\\bin`\*\* yolunu kopyalayın.

4\. Windows \*\*Sistem Ayarları\*\*'nı açın:

&#x20;  - Başlat menüsüne \*\*Ortam değişkenleri\*\* yazın ve \*\*Sistem ortam değişkenlerini düzenle\*\* seçeneğine tıklayın.

&#x20;  - \*\*Ortam Değişkenleri...\*\* butonuna basın.

&#x20;  - \*\*Sistem değişkenleri\*\* (veya Kullanıcı değişkenleri) kutusundan \*\*`Path`\*\* satırını seçip \*\*Düzenle...\*\* deyin.

&#x20;  - \*\*Yeni\*\* butonuna tıklayın ve \*\*`C:\\cmdpack\\LabTerm\\bin`\*\* yolunu yapıştırın.

&#x20;  - Tüm pencerelerde \*\*Tamam\*\* diyerek kaydedin.

5\. Yeni bir \*\*CMD\*\* penceresi açın ve kurulumu doğrulayın:



```bat

labterm version

```



> Not: Açık olan eski CMD pencereleri yeni `Path` değerini hemen görmez; mutlaka yeni bir CMD penceresi açın.



\## Komutlar



```bat

labterm version

labterm scan pc /w /-wd -ds

labterm /pc /sleep /f5

labterm /pc /sleep /ctrl

labterm /pc /-restart

labterm /pc /-poweroff

```



\- `scan pc`: `/w` (Windows ve araç taraması), `/-wd` (Defender durumu), `-ds` (disk alanları).

\- `/pc /sleep /<tuş>`: Desteklenen uyandırma tuşları `f1–f5`, `f12`, `a`, `n`, `c`, `d`, `e`, `f`, `g`, `ctrl`, `shift` (donanım/BIOS ve klavye wake desteğine bağlıdır).

\- `/pc /-restart`: Bilgisayarı yeniden başlatır.

\- `/pc /-poweroff`: Bilgisayarı kapatır.

