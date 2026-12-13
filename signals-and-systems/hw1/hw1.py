import numpy as np
import matplotlib
matplotlib.use('Agg') 
import matplotlib.pyplot as plt
from scipy import signal
from scipy.io import wavfile
import soundfile as sf
import os
from tqdm import tqdm

def myConv(x, nx, y, ny):    
    # 1. GİRİŞ VERİLERİNİ KONTROL ETME VE STANDARTLAŞTIRMA 
    if len(x) != len(nx):
        raise ValueError(f"x ve nx aynı uzunlukta olmalıdır, alınan: {len(x)} ve {len(nx)}")
    if len(y) != len(ny):
        raise ValueError(f"y ve ny aynı uzunlukta olmalıdır, alınan: {len(y)} ve {len(ny)}")
    if len(x) == 0 or len(y) == 0:
        raise ValueError("Giriş sinyalleri boş olamaz")
    
    # Giriş verilerini numpy dizilerine çeviriyoruz.
    x, y = np.asarray(x, dtype=float), np.asarray(y, dtype=float)
    nx, ny = np.asarray(nx, dtype=int), np.asarray(ny, dtype=int)
 
    # 2. ÇIKIŞ ZAMAN EKSENİNİ HESAPLAMA
    # Çıkış sinyalinin başlangıç zamanı, iki girişin başlangıç zamanlarının toplamıdır.
    # Bitiş zamanı da benzer şekilde bitiş zamanlarının toplamıdır.
    n_min, n_max = nx[0] + ny[0], nx[-1] + ny[-1]
    
    # Başlangıçtan bitişe kadar birer birer artan zaman vektörünü oluşturuyoruz.
    nz = np.arange(n_min, n_max + 1)
    
    # Çıkış sinyali olan z[n] dizisini, nz ile aynı uzunlukta, içi sıfırlarla dolu bir dizi olarak başlatıyoruz.
    z = np.zeros(len(nz))

    if 0 in nz:
        zero_idx = np.where(nz == 0)[0][0]
        print(f"n=0 örneği, çıktı dizisinde z[{zero_idx}] elemanına karşılık gelir")
    else:
        print(f"n=0, çıktı aralığında YOK (nz, {n_min}'den {n_max}'e kadar uzanır)")
    
    # 3. DIŞ DÖNGÜ: n ZAMAN İNDİSLERİ ÜZERİNDE GEZİNME
    # n_idx: z dizisindeki sırayı temsil eder.
    # n_val: gerçek zamanı temsil eder.
    for n_idx, n_val in enumerate(tqdm(nz, desc="Konvolüsyon İşleniyor", unit="örnek")):
        
        # Her bir 'n' anı için konvolüsyon toplamını tutacak geçici bir değişken (Akümülatör)
        conv_sum = 0.0
   
        # 4. İÇ DÖNGÜ: k ZAMAN İNDİSLERİ ÜZERİNDE GEZİNME
        # k_idx: x dizisindeki sırayı, k_val: x'in zaman eksenindeki konumunu temsil eder.
        for k_idx, k_val in enumerate(nx):
            
            # Formüldeki 'n-k' (ikinci sinyalin zamanda ters çevrilip kaydırılmış hali) zamanını hesapla.
            n_minus_k = n_val - k_val
       
            # 5. EŞLEŞME KONTROLÜ VE ÇARPIM ( x[k] * y[n-k] )
            # Eğer hesapladığımız (n-k) zamanı, y sinyalinin zaman ekseni (ny) içinde mevcutsa:
            if n_minus_k in ny:
                
                # Bu (n-k) zamanının ny dizisinde kaçıncı indekse (sıraya) denk geldiğini bul.
                y_idx = np.where(ny == n_minus_k)[0][0]
                
                # x[k] değeri ile y[n-k] değerini çarp ve genel toplama ekle.
                conv_sum += x[k_idx] * y[y_idx]
       
        # İç döngü bittiğinde, o anki n zamanı için hesaplanan toplamı z'nin ilgili sırasına kaydet.
        z[n_idx] = conv_sum
        
    return z, nz


def compare_convolution_methods():
    # ---- Veri Seti 1: Yalnızca pozitif değerler ----
    print("\n--- Veri Seti 1: Yalnızca Pozitif Değerler ---")
    x1 = np.array([1, 2, 3])
    nx1 = np.array([-1, 0, 1])
    y1 = np.array([2, 1])
    ny1 = np.array([0, 1])
    
    # myConv konvolüsyon
    z1_custom, nz1 = myConv(x1, nx1, y1, ny1)
    
    # Hazır Fonksiyon konvolüsyon (tam konvolüsyon için mode='full')
    z1_builtin = np.convolve(x1, y1, mode='full')
    # Hazır Fonksiyon için karşılık gelen indisleri hesapla
    nz1_builtin = np.arange(nx1[0] + ny1[0], nx1[-1] + ny1[-1] + 1)
    
    # Sonuçları yazdır
    print(f"\nGiriş sinyali x[n]:")
    for i, n in enumerate(nx1):
        print(f"  x[{n:2d}] = {x1[i]}")

    print(f"\nGiriş sinyali y[n]:")
    for i, n in enumerate(ny1):
        print(f"  y[{n:2d}] = {y1[i]}")

    print(f"\nmyConv sonucu z[n]:")
    for i, n in enumerate(nz1):
        print(f"  z[{n:2d}] = {z1_custom[i]:6.2f}")

    print(f"\nHazır Fonksiyon konvolüsyon sonucu z[n]:")
    for i, n in enumerate(nz1_builtin):
        print(f"  z[{n:2d}] = {z1_builtin[i]:6.2f}")


    mse1 = np.mean((z1_custom - z1_builtin) ** 2)
    print(f"\nOrtalama Karesel Hata (MSE): {mse1:.2e}")
    
    # Veri Seti 1 grafiği
    fig, axes = plt.subplots(3, 1, figsize=(10, 8))
    fig.suptitle('Veri Seti 1: Pozitif Değerler - Konvolüsyon Karşılaştırması', fontsize=12, fontweight='bold')
    
    axes[0].stem(nx1, x1, basefmt=' ')
    axes[0].set_ylabel('x[n]')
    axes[0].set_title('Giriş Sinyali x[n]')
    axes[0].grid(True, alpha=0.3)
    
    axes[1].stem(ny1, y1, basefmt=' ')
    axes[1].set_ylabel('y[n]')
    axes[1].set_title('Giriş Sinyali y[n]')
    axes[1].grid(True, alpha=0.3)
    
    axes[2].stem(nz1, z1_custom, linefmt='b-', markerfmt='bo', label='myConv', basefmt=' ')
    axes[2].stem(nz1_builtin, z1_builtin, linefmt='r--', markerfmt='r^', label='Hazır Fonksiyon', basefmt=' ')
    axes[2].set_ylabel('z[n]')
    axes[2].set_xlabel('n')
    axes[2].set_title('Konvolüsyon Sonucu (myConv vs Hazır Fonksiyon)')
    axes[2].legend()
    axes[2].grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('Q2_Dataset1_Positive.png', dpi=300, bbox_inches='tight')
    print("\nGrafik 'Q2_Dataset1_Positive.png' olarak kaydedildi")
    plt.close()
    
    # ---- Veri Seti 2: Negatif ve sıfır değerlerin karışımı ----
    print("\n" + "-"*70)
    print("--- Veri Seti 2: Karışık Değerler (Negatif, Sıfır, Pozitif) ---")
    x2 = np.array([2, -1, 3, 0])
    nx2 = np.array([-2, -1, 0, 1])
    y2 = np.array([1, -2, 1])
    ny2 = np.array([-1, 0, 1])
    
    # Özel konvolüsyon
    z2_custom, nz2 = myConv(x2, nx2, y2, ny2)
    
    # Hazır Fonksiyon konvolüsyon
    z2_builtin = np.convolve(x2, y2, mode='full')
    nz2_builtin = np.arange(nx2[0] + ny2[0], nx2[-1] + ny2[-1] + 1)
    
    # Sonuçları yazdır
    print(f"\nGiriş sinyali x[n]:")
    for i, n in enumerate(nx2):
        print(f"  x[{n:2d}] = {x2[i]:6.2f}")
    
    print(f"\nGiriş sinyali y[n]:")
    for i, n in enumerate(ny2):
        print(f"  y[{n:2d}] = {y2[i]:6.2f}")
    
    print(f"\nmyConv sonucu z[n]:")
    for i, n in enumerate(nz2):
        print(f"  z[{n:2d}] = {z2_custom[i]:6.2f}")
    
    print(f"\nHazır Fonksiyon konvolüsyon sonucu z[n]:")
    for i, n in enumerate(nz2_builtin):
        print(f"  z[{n:2d}] = {z2_builtin[i]:6.2f}")
    
    mse2 = np.mean((z2_custom - z2_builtin) ** 2)
    print(f"\nOrtalama Karesel Hata (MSE): {mse2:.2e}")
    
    # Veri Seti 2 grafiği
    fig, axes = plt.subplots(3, 1, figsize=(10, 8))
    fig.suptitle('Veri Seti 2: Karışık Değerler - Konvolüsyon Karşılaştırması', fontsize=12, fontweight='bold')
    
    axes[0].stem(nx2, x2, basefmt=' ')
    axes[0].set_ylabel('x[n]')
    axes[0].set_title('Giriş Sinyali x[n] (Karışık Değerler)')
    axes[0].grid(True, alpha=0.3)
    
    axes[1].stem(ny2, y2, basefmt=' ')
    axes[1].set_ylabel('y[n]')
    axes[1].set_title('Giriş Sinyali y[n] (Karışık Değerler)')
    axes[1].grid(True, alpha=0.3)
    
    axes[2].stem(nz2, z2_custom, linefmt='b-', markerfmt='bo', label='myConv', basefmt=' ')
    axes[2].stem(nz2_builtin, z2_builtin, linefmt='r--', markerfmt='r^', label='Hazır Fonksiyon', basefmt=' ')
    axes[2].set_ylabel('z[n]')
    axes[2].set_xlabel('n')
    axes[2].set_title('Konvolüsyon Sonucu (myConv vs Hazır Fonksiyon)')
    axes[2].legend()
    axes[2].grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('Q2_Dataset2_Mixed.png', dpi=300, bbox_inches='tight')
    print("\nGrafik 'Q2_Dataset2_Mixed.png' olarak kaydedildi")
    plt.close()

def load_audio_files():
    files_dict = {}
    
    for filename in ['X1.wav', 'X2.wav']:
        filepath = os.path.join(os.path.dirname(__file__), filename)
        if os.path.exists(filepath):
            try:
                data, fs = sf.read(filepath)
                if len(data.shape) > 1:
                    data = data[:, 0]  # Stereo ise yalnızca ilk kanalı al
                files_dict[filename.replace('.wav', '')] = (data, fs)
                print(f"{filename} yüklendi: {len(data)} örnek, {fs} Hz")
            except Exception as e:
                print(f"{filename} yüklenirken hata: {e}")
        else:
            print(f"{filename} bulunamadı. Lütfen önce kayıt yapın.")
    
    return files_dict

def plot_direct_output(x, nx, y_direct, ny_direct, M, A, label):
    fig, axes = plt.subplots(2, 1, figsize=(12, 6))
    fig.suptitle(f'6.2 Doğrudan Denklem Çıktısı: {label} (M={M}, A={A})', 
                 fontsize=12, fontweight='bold')
    
    # Giriş sinyali
    axes[0].plot(nx, x, 'b-', linewidth=0.5)
    axes[0].set_ylabel('x[n]')
    axes[0].set_title(f'Giriş Sinyali {label}')
    axes[0].set_xlabel('n (zaman)')
    axes[0].grid(True, alpha=0.3)
    
    # Doğrudan denklem çıktısı
    axes[1].plot(ny_direct, y_direct, 'r-', linewidth=0.5)
    axes[1].set_ylabel('y[n]')
    axes[1].set_title(f'Sistem Çıktısı (Doğrudan Denklem)')
    axes[1].set_xlabel('n (zaman)')
    axes[1].grid(True, alpha=0.3)
    
    plt.tight_layout()
    filename = f'Q4_Direct_{label}_M{M}_A{A}.png'
    plt.savefig(filename, dpi=300, bbox_inches='tight')
    print(f"Grafik '{filename}' olarak kaydedildi")
    plt.close()

# SORU 4
def calculate_impulse_response(M, A=0.5):    
    # Sistemdeki maksimum gecikme
    max_delay = 400 * M
    
    # İndeks vektörünü oluştur
    nh = np.arange(0, max_delay + 1)
    h = np.zeros_like(nh, dtype=float)
    
    # h[0] = 1 (x[n]'den)
    h[0] = 1.0
    
    # h[400k] = A*k  k=1'den M'ye kadar (gecikmeli ve ölçeklenmiş kopyalar)
    for k in range(1, M + 1):
        delay_idx = 400 * k
        if delay_idx < len(h):
            h[delay_idx] = A * k
    
    print(f"\n--- Dürtü Cevabı Açık Formu (M={M}, A={A}) ---")

    # Açık formu yaz
    terms = ["δ[n]"]
    for k in range(1, M + 1):
        terms.append(f"{A*k}·δ[n-{400*k}]")

    print(f"h[n] = {' + '.join(terms)}")
    print(f"h[n] = 0,  yukarıdaki n değerleri dışında")

    return h, nh


def apply_system_direct(x, nx, M, A=0.5):
    print(f"\n--- Sistem Doğrudan Uygulanıyor (M={M}, A={A}) ---")
    
    x = np.asarray(x, dtype=float)
    nx = np.asarray(nx, dtype=int)
    
    # Çıktıyı başlat
    y = x.copy()
    
    # Gecikmeli ve ölçeklenmiş kopyaları ekle
    for k in range(1, M + 1):
        delay = 400 * k
        scale = A * k
        
        # Gecikmeli versiyonu oluştur
        for i, n in enumerate(nx):
            # x[n-400k] değerini ara
            delayed_n = n - delay
            if delayed_n in nx:
                idx = np.where(nx == delayed_n)[0][0]
                y[i] += scale * x[idx]
    
    ny = nx  # Çıktı indeks vektörü girdiyle aynı
    
    print(f"Çıktı doğrudan denklem kullanılarak hesaplandı")
    
    return y, ny


def apply_system_convolution(x, nx, h, nh, M, A=0.5):
    print(f"\n--- Sistem Konvolüsyon Yöntemiyle Uygulanıyor (M={M}, A={A}) ---")
    
    # Konvolüsyoni gerçekleştir
    y_conv, ny_conv = myConv(x, nx, h, nh)
    
    print(f"Çıktı dürtü yanıtıyla konvolüsyon kullanılarak hesaplandı")
    
    return y_conv, ny_conv

def full_system_analysis(M_values=[3, 4, 5], A_values=[0.5]):
    audio_files = load_audio_files()

    for M in M_values:
        for A in A_values:
            print("\n" + "="*70)
            print(f"M={M}, A={A} İÇİN ANALİZ")
            print("="*70)
            
            h, nh = calculate_impulse_response(M, A)
            
            # X1'i işle
            x1, fs1 = audio_files.get('X1', (None, None))
            if x1 is not None:
                nx1 = np.arange(len(x1))
                y1_direct, ny1_direct = apply_system_direct(x1, nx1, M, A)
                plot_direct_output(x1, nx1, y1_direct, ny1_direct, M, A, 'X1')
                y1_conv, ny1_conv = apply_system_convolution(x1, nx1, h, nh, M, A)
                y1_builtin_full = np.convolve(x1, h, mode='full')
                y1_builtin = y1_builtin_full[:len(y1_conv)]

                plot_system_results(x1, nx1, h, nh, y1_direct, ny1_direct,
                                  y1_conv, ny1_conv, y1_builtin, M, A, 'X1')
                save_audio_results(y1_direct, fs1, f'Q4_X1_Output_M{M}_A{A}_Direct.wav')
                save_audio_results(y1_conv, fs1, f'Q4_X1_Output_M{M}_A{A}_Conv.wav')
                save_audio_results(y1_builtin, fs1, f'Q4_X1_Output_M{M}_A{A}_Builtin.wav')
                plot_audio_comparison(x1, y1_conv, y1_builtin, 'X1', M, A)

            # X2'yi işle
            x2, fs2 = audio_files.get('X2', (None, None))
            if x2 is not None:
                nx2 = np.arange(len(x2))
                y2_direct, ny2_direct = apply_system_direct(x2, nx2, M, A)
                plot_direct_output(x2, nx2, y2_direct, ny2_direct, M, A, 'X2')
                y2_conv, ny2_conv = apply_system_convolution(x2, nx2, h, nh, M, A)
                y2_builtin_full = np.convolve(x2, h, mode='full')
                y2_builtin = y2_builtin_full[:len(y2_conv)]

                plot_system_results(x2, nx2, h, nh, y2_direct, ny2_direct,
                                  y2_conv, ny2_conv, y2_builtin, M, A, 'X2')
                save_audio_results(y2_direct, fs2, f'Q4_X2_Output_M{M}_A{A}_Direct.wav')
                save_audio_results(y2_conv, fs2, f'Q4_X2_Output_M{M}_A{A}_Conv.wav')
                save_audio_results(y2_builtin, fs2, f'Q4_X2_Output_M{M}_A{A}_Builtin.wav')
                plot_audio_comparison(x2, y2_conv, y2_builtin, 'X2', M, A)

def plot_audio_comparison(x, y_conv, y_builtin, label, M, A):
    plot_limit = min(400 * M + len(x), len(y_conv))
    fig, axes = plt.subplots(3, 1, figsize=(12, 8))
    fig.suptitle(f'6.5 Seslendirme Dalga Formu: {label} (M={M}, A={A})', fontsize=12, fontweight='bold')

    axes[0].plot(x[:plot_limit], 'b-', linewidth=0.5)
    axes[0].set_title(f'Giriş Sinyali: {label}')
    axes[0].set_ylabel('Genlik')
    axes[0].set_xlabel('n (zaman)')
    axes[0].grid(True, alpha=0.3)

    axes[1].plot(y_conv[:plot_limit], 'r-', linewidth=0.5)
    axes[1].set_title('myConv Çıktısı')
    axes[1].set_ylabel('Genlik')
    axes[1].set_xlabel('n (zaman)')
    axes[1].grid(True, alpha=0.3)

    axes[2].plot(y_builtin[:plot_limit], 'g-', linewidth=0.5)
    axes[2].set_title('Hazır Fonksiyon Çıktısı')
    axes[2].set_ylabel('Genlik')
    axes[2].set_xlabel('n (zaman)')
    axes[2].grid(True, alpha=0.3)

    plt.tight_layout()
    filename = f'Q4_Audio_{label}_M{M}_A{A}.png'
    plt.savefig(filename, dpi=300, bbox_inches='tight')
    print(f"Grafik '{filename}' olarak kaydedildi")
    plt.close()


def plot_system_results(x, nx, h, nh, y_direct, ny_direct, y_conv, ny_conv, y_builtin, M, A, label):
    """
    Sistem analizi sonuçlarını çizer.
    """
    
    plot_limit = min(400 * M + len(x), len(y_conv))
    
    fig, axes = plt.subplots(4, 1, figsize=(12, 10))
    fig.suptitle(f'Sistem Analizi: {label} (M={M}, A={A})', fontsize=12, fontweight='bold')
    
    # Giriş sinyalini çiz
    axes[0].plot(nx[:plot_limit], x[:plot_limit], 'b-', linewidth=0.5)
    axes[0].set_ylabel('Giriş x[n]')
    axes[0].set_title(f'Giriş Sinyali {label}')
    axes[0].grid(True, alpha=0.3)
    
    # Dürtü yanıtını çiz (çubuk grafik)
    non_zero_h = np.where(h != 0)[0]
    axes[1].stem(nh[non_zero_h], h[non_zero_h], basefmt=' ')
    axes[1].set_ylabel('h[n]')
    axes[1].set_title('Dürtü Yanıtı')
    axes[1].grid(True, alpha=0.3)
    
    # Çıktıları çiz
    plot_limit_y = min(plot_limit, len(y_direct))
    axes[2].plot(ny_direct[:plot_limit_y], y_direct[:plot_limit_y], 'b-', linewidth=0.5, label='Doğrudan')
    axes[2].plot(ny_conv[:plot_limit_y], y_conv[:plot_limit_y], 'r--', linewidth=0.5, label='myConv', alpha=0.7)
    axes[2].set_ylabel('y[n]')
    axes[2].set_title('Çıktı: Doğrudan vs myConv')
    axes[2].legend()
    axes[2].grid(True, alpha=0.3)
    
    # Tüm çıktıları çiz
    axes[3].plot(ny_direct[:plot_limit_y], y_direct[:plot_limit_y], 'b-', linewidth=0.5, label='Doğrudan', alpha=0.8)
    axes[3].plot(ny_conv[:plot_limit_y], y_conv[:plot_limit_y], 'r--', linewidth=0.5, label='myConv', alpha=0.7)
    axes[3].plot(ny_conv[:plot_limit_y], y_builtin[:plot_limit_y], 'g:', linewidth=0.5, label='Hazır Fonksiyon', alpha=0.7)
    axes[3].set_xlabel('n')
    axes[3].set_title('Çıktı Karşılaştırması: Tüm Yöntemler')
    axes[3].legend()
    axes[3].grid(True, alpha=0.3)
    
    plt.tight_layout()
    filename = f'Q4_System_Analysis_{label}_M{M}_A{A}.png'
    plt.savefig(filename, dpi=300, bbox_inches='tight')
    print(f"Grafik '{filename}' olarak kaydedildi")
    plt.close()


def save_audio_results(signal_data, fs, filename):
    """
    Sinyali ses dosyası olarak kaydet.
    """
    try:
        # Kırpma (clipping) önlemek için normalize et
        max_val = np.max(np.abs(signal_data))
        if max_val > 1:
            signal_data = signal_data / max_val * 0.95
        
        sf.write(filename, signal_data, fs)
        print(f"Ses kaydedildi: {filename}")
    except Exception as e:
        print(f"{filename} kaydedilirken hata: {e}")


if __name__ == "__main__":
    compare_convolution_methods()
        
    full_system_analysis(M_values=[3], A_values=[0.8])