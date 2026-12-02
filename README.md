# Google Cloud Service Control — Demo

ICSI251, 2025-06-12-ны доголдол. Null handling, feature flag, retry storm-ийн сургалтын загвар. Зөвхөн өөрийн Linux компьютер эсвэл VM дээр ажиллуулна. Бодит сүлжээнд хүсэлт илгээхгүй.

## Хөрвүүлэх (GCC)

```bash
for f in null_pointer fixed_pointer feature_flag retry_simulation; do
    gcc -g -O0 -Wall -Wextra "$f.c" -o "$f"
done
ulimit -c 0
```

## Demo (1–2 минут)

```bash
./null_pointer
./fixed_pointer
./feature_flag on
./feature_flag off
./feature_flag emergency
./retry_simulation
```

Эхний болон feature_flag on команд зориуд null pointer алдаа үүсгэнэ (ердийн Linux орчинд SIGSEGV). fixed_pointer хүчингүй өгөгдлийг татгалзана. off болон emergency алдаатай функцийг тойрно; хуучин функц нь зөвхөн сургалтын загвар.

Retry simulation: 100 виртуал клиент, секундэд 10 хүсэлт боловсруулах хүчин чадал, 32 секундийн backoff хязгаар, seed 42. Immediate Retry, Exponential Backoff, Exponential Backoff + Jitter-ийг харьцуулна. Үр дүн results.csv файлд бичигдэнэ. Гаралтыг хадгалах бол `./retry_simulation | tee simulation_output.txt`.

Хязгаарлалт: өгөгдлийн сангийн хүчин чадал тогтмол, бодит сүлжээ болон процессын зэрэгцсэн ажиллагааг загварчлаагүй. rand() дараалал өөр C сан дээр ялгаатай байж болно.

Үндсэн эх сурвалж: https://status.cloud.google.com/incidents/ow5i3PPK96RduMcb1SsW
