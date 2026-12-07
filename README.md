# Shelfy - Aplikasi Perpustakaan Mini

## Deskripsi Aplikasi
**Shelfy** adalah aplikasi berbasis *Console/Terminal* yang dibangun menggunakan bahasa pemrograman **C**. Aplikasi ini dirancang untuk mempermudah pengelolaan data buku dan proses peminjaman di perpustakaan. 

Aplikasi ini memiliki **2 (dua) aktor** utama:
*   **Admin (Pengelola):** Bertugas mengelola koleksi buku, menyetujui pengajuan buku baru dari pengguna, dan memantau stok.
*   **Pengguna (Anggota):** Dapat mencari buku, mengajukan buku baru (masuk ke *draft*), serta melakukan peminjaman dan pengembalian buku.

**Fitur Unggulan:**
1.  **Sistem Login:** Membatasi hak akses antara Admin dan Pengguna.
2.  **Manajemen Stok Otomatis:** Stok berkurang 1 saat buku dipinjam, dan bertambah 1 saat dikembalikan.
3.  **Sistem Pengajuan Buku (Draft):** Pengguna dapat mengajukan buku baru, yang kemudian akan tampil di menu Admin untuk disetujui.
4.  **Pencarian Buku:** Memudahkan pencarian judul buku.
5.  **Validasi Hapus Buku:** Buku yang stoknya sedang dipinjam tidak dapat dihapus dari sistem.

---

## Use Case Diagram

Berikut adalah gambaran interaksi antara Aktor (Admin & Pengguna) dengan sistem aplikasi Shelfy.

![Use Case Diagram](UseCase.png)


---

## Rancangan UI (Mockup)
Rancangan antarmuka aplikasi dibuat menggunakan *Figma/Draw.io*. Berikut adalah beberapa layar utama aplikasi:

1.  **Halaman Login**
    ![Mockup Login](Login.png)
2.  **Halaman Daftar**
    ![Mockup Daftar](Daftar.png)
3.  **Halaman Utama**
    ![Mockup Menu](Menu.png)
4. **Halaman Mencari**
    ![Mockup Menu](Mencari.png)
5.  **Halaman Tambah Buku (Admin)**
    ![Mockup Tambah Buku](Tambah.png)
6. **Halaman Hapus**
    ![Mockup Menu](Hapus.png)    
7.  **Draft**
    ![Mockup Pengajuan](Draft.png)
8.  **Halaman Ajukan Buku (Pengguna)**
    ![Mockup Ajukan Buku](Pengajuan.png)
9. **Halaman Status dan Pinjam buku**
    ![Mockup Menu](StatusBuku.png)
10. **Halaman Balikin Buku**
    ![Mockup Menu](Membalikan.png)
---

## Hasil Program
![Hasil Program](HasilLogin.png)
![Hasil Program](HasilDataBuku.png)
![Hasil Program](HasilMencari.png)
![Hasil Program](HasilTambah.png)
![Hasil Program](HasilaHapus.png)

![Hasil Program](HasilPinjam.png)

![Hasil Program](HasilMengajukan.png)

![Hasil Program](HasilaHapus.png)

