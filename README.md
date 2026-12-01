# Google Cloud Service Control Outage Simulation

## Ерөнхий мэдээлэл

- Хичээл: Компьютерын системийн зарчим I
- Хичээлийн код: ICSI251
- Сэдэв: Google Cloud Service Control
- Судалж буй доголдол: 2025 оны 6-р сарын 12
- Ангилал: Cloud and Distributed Systems
- Програмчлалын хэл: C
- Үйлдлийн систем: Linux

## Төслийн зорилго

Google Cloud Service Control системийн 2025 оны
доголдлын үндсэн механизмуудыг C хэл ашиглан
загварчлах, шинжлэх, хамгаалалтын аргуудыг
турших зорилготой.

## Судалсан ойлголтууд

- Null Pointer Dereference
- Memory Access
- Segmentation Fault
- Exceptional Control Flow
- Process Management
- Feature Flag
- Red Button
- Crash Loop
- Thundering Herd
- Retry Storm
- Exponential Backoff
- Jittered Exponential Backoff

## Шаардлагатай хэрэгслүүд

- Linux
- GCC
- GDB
- AddressSanitizer
- Git

Ubuntu дээр суулгах:

```bash
sudo apt update
sudo apt install build-essential gdb git -y
```

## Туршилт 1: Null Pointer Dereference

```bash
gcc -g -O0 null_pointer.c -o null_pointer
./null_pointer
```

Хүлээгдэж буй үр дүн: Segmentation fault.

GDB ашиглан шинжлэх:

```bash
gdb ./null_pointer
```

GDB командууд:

```text
run
bt
print policy
info registers
disassemble check_quota
quit
```

AddressSanitizer ашиглах:

```bash
gcc -g -O0 -fsanitize=address null_pointer.c -o null_asan
./null_asan
```

## Туршилт 2: Null Pointer Fix

```bash
gcc -g -O0 fixed_pointer.c -o fixed_pointer
./fixed_pointer
```

NULL шалгалт ашиглан хүчингүй санах ойн
хандалтаас сэргийлнэ.

## Туршилт 3: Feature Flag and Red Button

```bash
gcc -g -O0 feature_flag.c -o feature_flag

./feature_flag on
./feature_flag off
./feature_flag emergency
```

- on: Segmentation fault
- off: Legacy function
- emergency: Red Button activated

## Туршилт 4: Crash Loop

```bash
gcc -g -O0 crash_loop.c -o crash_loop
./crash_loop
```

Service Control процесс таван удаа дараалан унана.

## Туршилт 5: Crash Loop Recovery

```bash
gcc -g -O0 crash_loop_fixed.c -o crash_loop_fixed
./crash_loop_fixed
```

Гурван удаагийн уналтын дараа Red Button
идэвхжиж, дөрөв дэх оролдлого амжилттай болно.

## Туршилт 6: Retry Simulation

```bash
gcc -g -O0 -Wall -Wextra retry_simulation.c -o retry_simulation

./retry_simulation | tee simulation_output.txt
```

Туршилтын параметрүүд:

- Виртуал процесс: 100
- Database capacity: 10 requests/second
- Maximum backoff: 32 seconds
- Maximum simulation time: 300 seconds
- Random seed: 42

## Туршилтын үр дүн

| Metric | Immediate | Exponential | Jitter |
|---|---:|---:|---:|
| Clients | 100 | 100 | 100 |
| Recovered | 100 | 100 | 100 |
| Total requests | 550 | 550 | 357 |
| Failed requests | 450 | 450 | 257 |
| Peak requests | 100 | 100 | 100 |
| Overload seconds | 9 | 9 | 8 |
| Recovery time | 10s | 160s | 24s |

## Графикууд

### Database Request Load

![Request Load](graphs/request_load.png)

### Service Recovery

![Recovery](graphs/recovery.png)

### Failed Requests

![Failed Requests](graphs/failed_requests.png)

### Recovery Time

![Recovery Time](graphs/recovery_time.png)

## Дүгнэлт

Jitter ашигласнаар:

- Амжилтгүй хүсэлт 42.89%-иар буурсан.
- Нийт хүсэлт 35.09%-иар буурсан.
- Exponential Backoff-той харьцуулахад
  сэргэлтийн хугацаа 85%-иар багассан.

Exponential Backoff дангаараа процессуудын
зэрэг хандах асуудлыг бүрэн шийдвэрлээгүй.
Jitter нэмснээр дахин оролдлогууд хугацааны
хувьд тархаж, давтан ачаалал буурсан.

## Туршилтын хязгаарлалт

Энэ төсөл нь Google-ийн бодит эх код болон
дэд бүтцийг хуулбарлаагүй сургалтын загвар юм.

100 процессыг өгөгдлийн бүтцээр төлөөлсөн.
Бодит Google Cloud-д хүсэлт илгээгээгүй.

Өгөгдлийн сангийн хүчин чадлыг тогтмол гэж
үзсэн тул бодит системийн overload, timeout,
network latency зэргийг бүрэн загварчлаагүй.

## Аюулгүй байдал

Туршилтуудыг зөвхөн локал компьютер дээр
ажиллуулна. Null Pointer туршилт нь зориудаар
программын уналт үүсгэдэг.

## Үндсэн эх сурвалж

Google Cloud Official Incident Report:
https://status.cloud.google.com/incidents/ow5i3PPK96RduMcb1SsW

## AI ашиглалт

ChatGPT-ийг ойлголт судлах, кодын ноорог
бэлтгэх, туршилтын үр дүнг шинжлэхэд ашигласан.
Туршилтуудыг локал Linux орчинд ажиллуулсан.
