import sounddevice as sd
import soundfile as sf
import time

# Kayıt parametreleri
duration_x1 = 5   # X1 için 5 saniye
duration_x2 = 10  # X2 için 10 saniye
fs = 1000         # Örnekleme frekansı (Hz) 

# --- X1 KAYDI (5 Saniye) ---
print("--- X1 KAYDI BAŞLIYOR ---")
print(f"{duration_x1} saniye boyunca kaydediliyor... Konuşabilirsiniz!")
recording_x1 = sd.rec(int(duration_x1 * fs), samplerate=fs, channels=1, dtype='float32')
sd.wait() # Kaydın bitmesini bekle
sf.write('X1.wav', recording_x1, fs)
print("Kayıt 'X1.wav' olarak başarıyla kaydedildi.\n")

time.sleep(3) 

# --- X2 KAYDI (10 Saniye) ---
print("--- X2 KAYDI BAŞLIYOR ---")
print(f"{duration_x2} saniye boyunca kaydediliyor... Konuşabilirsiniz!")
recording_x2 = sd.rec(int(duration_x2 * fs), samplerate=fs, channels=1, dtype='float32')
sd.wait() # Kaydın bitmesini bekle
sf.write('X2.wav', recording_x2, fs)
print("Kayıt 'X2.wav' olarak başarıyla kaydedildi.\n")

print("Her iki kayıt da tamamlandı!")