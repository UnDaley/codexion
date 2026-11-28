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
| P4 | init.c (`init_dongles`, `init_coders`, `init_sim`) | ⏳ **ŞU AN BURADAYIZ** |
| P4 | cleanup.c (mutex destroy + free) + valgrind | ⬜ |
| P5 | log.c (log_mutex ile korunan çıktı) | ⬜ |
| P6 | coder.c (dongle'sız basit döngü) | ⬜ |
| P7 | heap.c + dongle.c (priority queue, FIFO/EDF, cooldown, cond var) | ⬜ |
| P8 | monitor.c (burnout tespiti ≤10 ms, durdurma) | ⬜ |
| P9 | README (İngilizce), norminette, helgrind/valgrind | ⬜ |

## Şu anki adım: init.c

- `init_dongles`: `malloc` + her dongle için `pthread_mutex_init`, `taken = 0`, `free_at = 0`
- `init_coders` (kendim yazacağım): `id = i + 1`, `compile_count = 0`, `last_compile = 0`,
  `state_mutex` init, `left = &sim->dongles[i]`, `right = &sim->dongles[(i + 1) % n]`, `sim = sim`
- `init_sim`: `stop = 0`, pointer'lar `NULL`, `stop_mutex` ve `log_mutex` init, sonra ikisini çağır
- Sonra: header'a `int init_sim(t_sim *sim);`, Makefile `SRCS`'e `init.c`
- Cevaplanacak soru: `n_coders = 1` iken `left` ve `right` neyi gösterir?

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

## Not

- Ev kotası 4,7 GB. Dolarsa dosyalar 0 bayt kaydediliyor! `df -h ~` ile kontrol et.
