# Codexion — İlerleme Notları

> Bu dosya kişisel not. Teslim etmeden önce sil (ya da `.gitignore`'a ekle).
> Başka bir bilgisayarda devam ederken Claude'a: "ILERLEME.md dosyasını oku, kaldığımız yerden devam edelim" de.

## Çalışma şekli

- Kodu **ben yazıyorum**, Claude anlatıyor, örnek gösteriyor ve kontrol ediyor.
  (PDF'teki AI kuralları: savunmada her satırı açıklayabilmeliyim, "Recode" bölümünde canlı değişiklik istenebilir.)
- Adım adım ilerliyoruz, her adım sonunda `make` ile derleyip test ediyoruz.
- Dil: Türkçe. README ise **İngilizce** olmalı (PDF şartı).

## Öğrenilen konular

- [x] Thread nedir, `pthread_create` / `pthread_join`
- [x] Bellek paylaşımı: her thread'in kendi stack'i var, adres alanı ortak
- [x] Aynı adresi paylaşma tuzağı (`&i`) → her thread'e kendi kutusu (`ids[i]`, struct)
- [x] Struct ile thread'e veri gönderme, `.` ve `->` farkı
- [x] Data race: sayaç deneyi (3.000.000 yerine ~1.500.000 çıktı), `sayac++` = oku/arttır/yaz
- [ ] Mutex pratiği (sayaç deneyinde kilit ekleme) — atlandı, log.c'de yapılacak
- [ ] Condition variable

## Proje adımları

| # | Dosya | Durum |
|---|---|---|
| P1 | Makefile | ✅ Bitti (relink yok, `SRCS` dosya doldukça büyüyor) |
| P2 | codexion.h + parse.c | ✅ Bitti, 11 test geçti |
| P3 | time.c (`get_time_ms`, `precise_sleep`) | ✅ Bitti, 200 ms ölçüldü |
| P4 | codexion.h struct'ları | ✅ `t_dongle`, `t_coder`, `t_sim` yazıldı |
| P4 | init.c (`init_dongles`, `init_coders`, `init_sim`) | ✅ Bitti, norminette OK |
| P4 | cleanup.c (`cleanup_sim`: mutex destroy + free) + valgrind | ✅ Bitti, 0 leak |
| P5 | log.c (log_mutex ile korunan çıktı) | ⏳ **ŞU AN BURADAYIZ** |
| P6 | coder.c (dongle'sız basit döngü) | ⬜ |
| P7 | heap.c + dongle.c (priority queue, FIFO/EDF, cooldown, cond var) | ⬜ |
| P8 | monitor.c (burnout tespiti ≤10 ms, durdurma) | ⬜ |
| P9 | README (İngilizce), norminette, helgrind/valgrind | ⬜ |

## Şu anki adım: log.c

- `log_state(coder, mesaj)`: `log_mutex` kilitle, `get_time_ms() - start_time` ile `X mesaj` yazdır, kilidi aç
- `stop` bayrağı set edilmişse mesaj basma (burnout mesajı hariç)
- Sonra: header prototipi, Makefile `SRCS`'e `log.c`
- Not: 1 coder iken `left` ve `right` aynı dongle'ı gösteriyor (test edildi) → coder.c'de özel durum

## Tasarım kararları

- Global değişken yok. Her şey `t_sim` içinde, thread'lere pointer ile veriliyor.
- `scheduler` sayı olarak tutuluyor: `# define FIFO 0`, `# define EDF 1`
- Zamanlar `long` ve milisaniye.
- `coders[i]` → sol `dongles[i]`, sağ `dongles[(i + 1) % n]` (yuvarlak masa)
- `state_mutex`: coder'ın `last_compile` / `compile_count` alanlarını korur (coder yazar, monitor okur)
- `stop_mutex`: `stop` bayrağını korur. `log_mutex`: çıktıyı korur.
- Hata mesajı `main` içinde basılıyor (parse.c 5 fonksiyon sınırında).

## PDF'ten akılda tutulacaklar

- Argümanlar: `number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler`
- Loglar: `X has taken a dongle`, `is compiling`, `is debugging`, `is refactoring`, `burned out`
- İzinli fonksiyonlar: pthread_* (mutex + cond), gettimeofday, clock_gettime, usleep, write,
  malloc, free, printf, fprintf, strcmp, strlen, atoi, memset. **Libft yok.**
- 1 coder → 1 dongle (compile edemez, burnout olmalı)
- Her dongle mutex ile korunmalı; cooldown zorunlu
- FIFO/EDF için **kendi heap'imiz** zorunlu; EDF'de eşitlikte tie-breaker gerekli
- Ayrı **monitor** thread'i; burnout logu ≤ 10 ms içinde
- Log mutex ile serileştirilmeli
- README: ilk satır italik "This project has been created as part of the 42 curriculum by mtopal",
  Description, Instructions, Resources (+ AI kullanımı), **Blocking cases handled**, **Thread synchronization mechanisms**

## Teslimden önce

- [ ] `thread_deneme.c`, `deneme`, `a.out`, `.vscode/`, bu dosyayı sil
- [ ] main'deki test `printf` satırlarını sil
- [ ] norminette, valgrind, helgrind / `-fsanitize=thread`

## Son yapılanlar (2026-11-29)

- init.c bitti: `init_dongles`, `init_coders`, `init_sim` (norminette OK)
- cleanup.c bitti: `cleanup_sim` (dongle + coder + stop + log mutex destroy, free). valgrind: 0 leak
- main geçici olarak şunu yapıyor: parse_args → init_sim → test printf → cleanup_sim (test printf'i sonra silinecek)
- `.gitignore`: `*.o`, `codexion`, `a.out`, `deneme` eklendi, repodan çıkarıldı
- Test: 1 coder iken `left` ve `right` aynı dongle'ı gösteriyor (beklenen)
- Öğrenilen: `.` ve `->` farkı, `struct s_sim` ön bildirimi (t_coder içinde t_sim henüz yok),
  mutex_init neden şart (malloc içini temizlemez), her dongle'ın ayrı mutex'i neden var
- Editör uyarısı: Claude dosyayı diskten değiştirirse sekmede "kaydedilmemiş" görünür.
  Ctrl+S yapma, `File: Revert File` ile diskteki hali yükle.
- `coders.sim` adında 0 baytlık başıboş dosya var, silinecek

## Not

- Ev kotası 4,7 GB. Dolarsa dosyalar 0 bayt kaydediliyor! `df -h ~` ile kontrol et.
