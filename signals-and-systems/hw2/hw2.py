import numpy as np
import matplotlib.pyplot as plt
from PIL import Image
from scipy import ndimage

# 1. GORUNTUNUN OKUNMASI VE GOSTERILMESI

# Goruntuyu oku ve gri seviyeye cevir
img = np.array(Image.open('noisy_image.png').convert('L'), dtype=np.float64)
rows, cols = img.shape

print("=" * 60)
print("1. GORUNTU BILGILERI")
print("=" * 60)
print(f"Boyut          : {rows} x {cols}")
print(f"Piksel araligi : [{img.min():.0f}, {img.max():.0f}]")
print(f"Ortalama       : {img.mean():.2f}")
print("Gurultu tipi   : Capraz cizgili periyodik desen (diagonal stripes)")

# 2. 2B FOURIER DONUSUMUNUN HESAPLANMASI

# 2B Ayrik Fourier Donusumu
F = np.fft.fft2(img)

# DC bileseni spektrumun merkezine tasi
Fshift = np.fft.fftshift(F)

# 3. GENLIK SPEKTRUMUNUN GORSELLESTIRILMESI

# Genlik spektrumu
magnitude = np.abs(Fshift)

# Logaritmik genlik spektrumu 
log_magnitude = np.log1p(magnitude)  # log(1 + |F|)

# 4. GURULTU FREKANSLARININ OTOMATIK TESPITI

crow, ccol = rows // 2, cols // 2

# Merkez icin disma maskesi olustur
Y, X = np.ogrid[:rows, :cols]
dist_from_center = np.sqrt((Y - crow) ** 2 + (X - ccol) ** 2)

# Merkez etrafindaki bolgeyi dislama yaricapi
dc_exclude_radius = 15
center_mask = dist_from_center >= dc_exclude_radius

# Periyodik gurultu tepeleri lineer spektrumda parlaktir
# Bu yuzden tespiti lineer genlik uzerinde yapiyoruz.

# Lokal maksimum: her piksel kendi NxN komsulugunda en buyukse pik adayidir
neighborhood = 9
local_max = ndimage.maximum_filter(magnitude, size=neighborhood) == magnitude

# Esik: en parlak DC-disi pikin belirli bir oraninin uzerindeki tepeler.
# Bu goruntude birincil gurultu pikleri ~%100, ikinci harmonikleri ~%18
# seviyesinde. 0.15 esigi gurultu piklerini yakalar.
max_non_dc = magnitude[center_mask].max()
peaks_binary = local_max & center_mask & (magnitude > 0.15 * max_non_dc)

# Tespit edilen tepelerin (satir, sutun) koordinatlari
peak_coords_all = [tuple(p) for p in np.argwhere(peaks_binary)]

# HEURISTIK: gercek periyodik gurultu pikleri merkez eksenlerin UZAGINDA olur.
# Merkez satir/sutununa cok yakin pikler genellikle goruntu icerigindeki
# yatay/dikey kenarlardan gelir, gurultuden degil.
# Bu nedenle |du|<5 veya |dv|<5 olan pikleri disariyoruz.
axis_exclude = 5
peak_coords = [(r, c) for (r, c) in peak_coords_all
               if abs(r - crow) >= axis_exclude and abs(c - ccol) >= axis_exclude]

print()
print("=" * 60)
print("4. TESPIT EDILEN GURULTU TEPELERI")
print("=" * 60)
print(f"{'Pik No':<8}{'Satir':<10}{'Sutun':<10}{'Merkeze Gore':<20}{'Aciklama':<30}")
print("-" * 78)
for i, (r, c) in enumerate(peak_coords, 1):
    dr, dc = r - crow, c - ccol
    # Konjuge cifti (simetrigi) var mi kontrol et
    sym_exists = any((abs((r2 - crow) + dr) <= 1 and abs((c2 - ccol) + dc) <= 1)
                     for r2, c2 in peak_coords if (r2, c2) != (r, c))
    aciklama = "Gurultu bileseni (simetrik cift)" if sym_exists else "Gurultu bileseni"
    print(f"{i:<8}{r:<10}{c:<10}({dr:+d}, {dc:+d}){'':<8}{aciklama:<30}")

# 5. FREKANS ALANINDA NOTCH FILTRE TASARIMI

def create_notch_filter(shape, peaks, radius):
    """Verilen tepe noktalari etrafinda dairesel notch filtre olustur."""
    H = np.ones(shape, dtype=np.float64)
    Yg, Xg = np.ogrid[:shape[0], :shape[1]]
    for (r, c) in peaks:
        d = np.sqrt((Yg - r) ** 2 + (Xg - c) ** 2)
        H[d < radius] = 0.0
    return H

radii = [3, 5, 7]  # Karsilastirilacak filtre yaricaplari
results = {}

print()
print("=" * 60)
print("5. NOTCH FILTRE UYGULAMASI")
print("=" * 60)

for radius in radii:
    # Filtre maskesi
    H = create_notch_filter(img.shape, peak_coords, radius)

    # Frekans uzayinda filtreleme
    G_shift = Fshift * H

    # 6. TERS FOURIER DONUSUMU ILE GORUNTUNUN GERI OLUSTURULMASI

    # Once ifftshift, sonra ters Fourier, sonra reel kisim
    G = np.fft.ifftshift(G_shift)
    img_filtered = np.real(np.fft.ifft2(G))

    # Filtrelenmis spektrumun log gosterimi
    log_mag_filtered = np.log1p(np.abs(G_shift))

    results[radius] = {
        'img': img_filtered,
        'log_mag': log_mag_filtered,
        'H': H,
    }

    print(f"Yaricap = {radius}: filtrelendi (kaldirilan piksel sayisi: "
          f"{int((1 - H).sum())})")

# GORSELLESTIRMELER

best_r = 5  

def save_single(arr, title, fname, cmap='gray', overlays=None):
    """Tek bir gorseli baslikla beraber PNG olarak kaydet."""
    fig, ax = plt.subplots(figsize=(5, 5))
    ax.imshow(arr, cmap=cmap)
    ax.set_title(title)
    ax.axis('off')
    if overlays:
        for (r, c) in overlays:
            ax.add_patch(plt.Circle((c, r), 6, color='red', fill=False, lw=1.5))
    plt.tight_layout()
    plt.savefig(fname, dpi=120, bbox_inches='tight')
    plt.close()


# Bulgular
save_single(img, '1. Gurultulu Goruntu', 'fig1_gurultulu.png')
save_single(magnitude, '2. Fourier Genlik Spektrumu |F(u,v)|', 'fig2_genlik.png')
save_single(log_magnitude, '3. Logaritmik Genlik Spektrumu log(1+|F|)',
            'fig3_log_genlik.png')
save_single(log_magnitude, '4. Belirlenen Gurultu Frekanslari',
            'fig4_pikler.png', overlays=peak_coords)
save_single(results[best_r]['H'], f'5. Filtre Maskesi H(u,v) (r={best_r})',
            'fig5_maske.png')
save_single(results[best_r]['log_mag'],
            f'6. Filtrelenmis Log Spektrum (r={best_r})',
            'fig6_filtreli_spektrum.png')
save_single(results[best_r]['img'],
            f'7. Temizlenmis Goruntu (r={best_r})',
            'fig7_temizlenmis.png')

# Yaricap karsilastirmasi
fig_cmp, axes_cmp = plt.subplots(1, len(radii), figsize=(4 * len(radii), 4))
for i, radius in enumerate(radii):
    axes_cmp[i].imshow(results[radius]['img'], cmap='gray')
    axes_cmp[i].set_title(f'Yaricap r = {radius}')
    axes_cmp[i].axis('off')
plt.tight_layout()
plt.savefig('fig8_yaricap_karsilastirma.png', dpi=120, bbox_inches='tight')
plt.close()