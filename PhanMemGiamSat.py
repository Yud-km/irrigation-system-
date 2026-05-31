import serial
import tkinter as tk
from tkinter import ttk
from tkinter import font
from PIL import Image, ImageTk
import time
import threading

# Khởi tạo kết nối Serial
arduino_port = "COM3"  # Thay bằng cổng serial của Arduino (COMx trên Windows)
baud_rate = 115200  # Tốc độ baud phù hợp với Arduino
serial_connection = serial.Serial(arduino_port, baud_rate, timeout=1)

# Biến lưu trữ trạng thái cuối cùng
last_data = {
    "TIME": "Chưa có dữ liệu",
    "M1": "Chưa có dữ liệu",
    "M2": "Chưa có dữ liệu",
    "PUMP": "Chưa có dữ liệu",
    "VALVE1": "Chưa có dữ liệu",
    "VALVE2": "Chưa có dữ liệu",
}

# Hàm đọc dữ liệu từ Arduino
def read_data():
    try:
        line = serial_connection.readline().decode("utf-8").strip()
        return line
    except:
        return None

# Hàm cập nhật giao diện
def update_gui():
    while True:
        data = read_data()
        if data:
            # Phân tích dữ liệu và cập nhật trạng thái
            if "TIME" in data:
                last_data["TIME"] = f"Thời gian: {data.split(': ')[1]}"
            elif "M1" in data:
                last_data["M1"] = f"Độ ẩm khu vực 1: {data.split(': ')[1]}%"
            elif "M2" in data:
                last_data["M2"] = f"Độ ẩm khu vực 2: {data.split(': ')[1]}%"
            elif "PUMP" in data:
                last_data["PUMP"] = f"Bơm: {data.split(': ')[1]}"
            elif "VALVE1" in data:
                last_data["VALVE1"] = f"Van 1: {data.split(': ')[1]}"
            elif "VALVE2" in data:
                last_data["VALVE2"] = f"Van 2: {data.split(': ')[1]}"

        # Cập nhật giao diện từ trạng thái cuối cùng
        time_label.config(text=last_data["TIME"])
        moisture1_label.config(text=last_data["M1"])
        moisture2_label.config(text=last_data["M2"])
        pump_label.config(text=last_data["PUMP"])
        valve1_label.config(text=last_data["VALVE1"])
        valve2_label.config(text=last_data["VALVE2"])

        # Cập nhật màu sắc cho bơm và van
        pump_label.config(background="green" if "ON" in last_data["PUMP"] else "red")
        valve1_label.config(background="green" if "ON" in last_data["VALVE1"] else "red")
        valve2_label.config(background="green" if "ON" in last_data["VALVE2"] else "red")

        time.sleep(0.1)

# Thoát chương trình khi nhấn ESC
def close_app(event=None):
    root.destroy()

# Tạo giao diện với Tkinter
root = tk.Tk()
root.title("Giám sát hệ thống tưới tự động")
root.attributes("-fullscreen", True)  # Mở toàn màn hình

# Phím ESC để thoát
root.bind("<Escape>", close_app)

# Phông chữ
title_font = font.Font(family="Arial", size=30, weight="bold")  # Tiêu đề lớn hơn
label_font = font.Font(family="Arial", size=24)  # Thông số lớn hơn
footer_font = font.Font(family="Arial", size=15, slant="italic")  # Chữ nhỏ hơn cho footer

# Thêm logo ở góc trên bên trái
logo_path = r"D:\UET courses\Nhap mon tu dong hoa\Bao cao TDH\logo.jpg"  # Đường dẫn tới logo
logo_image = Image.open(logo_path)
logo_image = logo_image.resize((150, 150), Image.LANCZOS)  # Kích thước logo 100x100
logo_photo = ImageTk.PhotoImage(logo_image)

logo_label = tk.Label(root, image=logo_photo)
logo_label.place(x=10, y=10)  # Logo ở góc trên bên trái

# Tiêu đề chính
title_label = tk.Label(root, text="GIÁM SÁT HỆ THỐNG TƯỚI TỰ ĐỘNG", font=title_font, anchor="center")
title_label.pack(pady=20)

# Tạo khung chứa các thành phần
frame = ttk.Frame(root, padding="20")
frame.place(relx=0.125, rely=0.2, relwidth=0.75, relheight=0.65)  # Chiếm 3/4 màn hình

# Thời gian
time_label = tk.Label(frame, text=last_data["TIME"], font=label_font, anchor="center")
time_label.pack(pady=20)

# Khung cho độ ẩm
moisture_frame = tk.LabelFrame(frame, text="Độ ẩm khu vực", font=label_font, padx=20, pady=20)
moisture_frame.pack(pady=20, fill="both", expand=True)

moisture1_label = tk.Label(moisture_frame, text=last_data["M1"], font=label_font, anchor="center")
moisture1_label.pack(side="left", expand=True, padx=20)

moisture2_label = tk.Label(moisture_frame, text=last_data["M2"], font=label_font, anchor="center")
moisture2_label.pack(side="left", expand=True, padx=20)

# Khung cho bơm và van
pump_valve_frame = tk.LabelFrame(frame, text="Trạng thái bơm và van", font=label_font, padx=20, pady=0)
pump_valve_frame.pack(pady=20, fill="both", expand=True)

pump_label = tk.Label(pump_valve_frame, text=last_data["PUMP"], font=label_font, anchor="center", background="lightgray")
pump_label.pack(pady=10, fill="x")

valve1_label = tk.Label(pump_valve_frame, text=last_data["VALVE1"], font=label_font, anchor="center", background="lightgray")
valve1_label.pack(pady=10, fill="x")

valve2_label = tk.Label(pump_valve_frame, text=last_data["VALVE2"], font=label_font, anchor="center", background="lightgray")
valve2_label.pack(pady=10, fill="x")

# Footer "Ấn ESC để thoát"
footer_label = tk.Label(root, text="Ấn ESC để thoát", font=footer_font, anchor="center")
footer_label.pack(side="bottom", pady=10)

# Khởi động thread đọc dữ liệu
thread = threading.Thread(target=update_gui, daemon=True)
thread.start()

# Khởi chạy giao diện
root.mainloop()

# Đóng kết nối khi thoát chương trình
serial_connection.close()
