# To'lovlar kuzatuvi (Payment Tracker)

Shaxsiy oylik to'lovlarni (internet, kommunal xizmatlar, ijara va boshqalar) boshqarish, to'langanlik holatini belgilash hamda umumiy to'langan summa va qolgan qarzni hisoblash uchun C++ tilida yozilgan konsol ilovasi.

## Funksional imkoniyatlar

- **To'lov qo'shish:** Yangi to'lov nomi va summasini kiritish.
- **Ro'yxatni ko'rish:** Barcha to'lovlarni `[TO'LANGAN]` yoki `[KUTILMOQDA]` holati bilan ko'rsatish.
- **To'landi deb belgilash:** Tanlangan to'lov holatini o'zgartirish va takroriy to'lovdan himoyalash.
- **Moliyaviy hisobot:** Jami to'langan summa va qolgan qarzni avtomatik hisoblash.
- **Xatolardan himoya:** Noto'g'ri ma'lumot (harf yoki mavjud bo'lmagan raqam) kiritilganda dastur to'xtab qolmasdan xato xabarini chiqaradi.

## Ma'lumot tuzilmasi (`struct`)

Har bir to'lov ma'lumotlari `Tolov` tuzilmasida saqlanadi:

```cpp
struct Tolov {
    string nomi;       // To'lov nomi (masalan, "Internet")
    long long summa;   // To'lov miqdori (so'mda)
    bool tolangan;     // Holat bayrog'i: true (to'langan), false (kutilmoqda)
};
```

## Ishga tushirish

Kompilyatsiya qilish va dasturni ishga tushirish uchun terminalda quyidagi buyruqlarni bajaring:

```bash
g++ -std=c++17 main.cpp -o tolovlar
./tolovlar
```

*(Windows CMD uchun: `tolovlar`)*

## Namuna natija va skrinshot

![Dastur ishlash jarayoni](demo.png)

```text
1. Qo'shish | 2. Ro'yxat | 3. To'landi deb belgilash | 4. Hisobot | 0. Chiqish
Tanlov: 1
To'lov nomi: Internet
Summa (so'm): 50000
To'lov qo'shildi (raqami: 1).

Tanlov: 4
To'langan: 50000 so'm
Qarz (kutilmoqda): 30000 so'm
```

## Nimani o'rgandim

- `struct` va `vector` yordamida dinamik ma'lumotlar ro'yxatini tuzishni;
- `bool` holat bayrog'i orqali shartli hisob-kitoblar qilishni;
- Foydalanuvchi kiritgan ma'lumotlarni `try / catch / throw` mexanizmi bilan xatolardan himoyalashni;
- Kiritish oqimi (`getline`) tugaganda dasturni xavfsiz yakunlashni.

## Keyingi reja

- Har bir to'lov uchun **to'lov muddati (sana)** va kechikish jarimasini qo'shish;
- Ma'lumotlarni faylga (`fstream`) saqlash orqali dastur yopilganda ham yo'qolmasligini ta'minlash.