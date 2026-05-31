# He Thong Tuoi Tu Dong

## Giới thiệu
Dự án này xây dựng hệ thống tưới tiêu tự động có khả năng điều khiển bơm nước và van tưới dựa trên thời gian cài đặt và độ ẩm đất. Hệ thống giúp tự động hóa quá trình tưới cây, giảm thao tác thủ công và hỗ trợ giám sát trạng thái hoạt động thông qua giao diện phần mềm.
Project bao gồm code điều khiển vi điều khiển, giao diện giám sát viết bằng Python, mô phỏng mạch trên Proteus và báo cáo mô tả chi tiết hệ thống.

## Chức năng
* Đọc giá trị độ ẩm đất từ cảm biến.
* Tự động bật/tắt bơm nước theo độ ẩm đất.
* Tưới nước theo thời gian cài đặt.
* Điều khiển bơm nước.
* Điều khiển van tưới.
* Hiển thị và giám sát trạng thái hệ thống.
* Giao tiếp giữa vi điều khiển và phần mềm giám sát.
* Có giao diện điều khiển để theo dõi độ ẩm, trạng thái bơm và van.
* Mô phỏng mạch điều khiển trên Proteus.

## Công nghệ sử dụng
* Ngôn ngữ C/C++ cho vi điều khiển trên Arduino IDE
* Python: thiết kế giao diện giám sát và điều khiển
* Proteus: Thiết kế mạch mô phỏng và PCB
* Giao tiếp Serial UART
* Cảm biến độ ẩm đất
* Relay điều khiển bơm và van

## Phần cứng
| Thiết bị           | Mô tả                                   |
| ------------------ | --------------------------------------- |
| Vi điều khiển      | Bộ điều khiển trung tâm của hệ thống    |
| Cảm biến độ ẩm đất | Đo độ ẩm của đất                        |
| Bơm nước           | Cấp nước cho hệ thống tưới              |
| Van điện từ        | Đóng/mở đường nước tưới                 |
| Relay              | Điều khiển bơm và van                   |
| Nguồn cấp          | Cấp nguồn cho vi điều khiển, bơm và van |
| Máy tính           | Chạy phần mềm giám sát và điều khiển    |

## Nguyên lý hoạt động
Hệ thống hoạt động dựa trên hai chế độ chính: tưới theo độ ẩm và tưới theo thời gian.
Ở chế độ tưới theo độ ẩm, cảm biến độ ẩm đất liên tục gửi giá trị về vi điều khiển. Nếu độ ẩm đất thấp hơn ngưỡng cài đặt, vi điều khiển sẽ bật relay để kích hoạt bơm nước và mở van tưới. Khi độ ẩm đạt ngưỡng yêu cầu, hệ thống sẽ tắt bơm và đóng van.
Ở chế độ tưới theo thời gian, hệ thống sẽ bật bơm và van theo khoảng thời gian được thiết lập trước. Sau khi hết thời gian tưới, bơm và van sẽ tự động tắt.
Phần mềm giám sát trên máy tính dùng để hiển thị giá trị cảm biến, trạng thái bơm, trạng thái van và hỗ trợ điều khiển hệ thống.

## Cấu trúc thư mục
```text
.
├── Anh_thuc_te.jpg
├── Bao_Cao_NMTDH.pdf
├── HeThongTuoiTuDong.ino
├── PhanMemGiamSat.py
├── TuoiTuDong_2.pdsprj
└── README.md
```
| File                    | Mô tả                                            |
| ----------------------- | ------------------------------------------------ |
| `Anh_thuc_te.jpg`       | Hình ảnh thực tế của mô hình hệ thống            |
| `Bao_Cao_NMTDH.pdf`     | Báo cáo chi tiết về đề tài                       |
| `HeThongTuoiTuDong.ino` | Code điều khiển hệ thống tưới tự động            |
| `PhanMemGiamSat.py`     | Phần mềm giám sát và điều khiển viết bằng Python |
| `TuoiTuDong_2.pdsprj`   | File mô phỏng mạch trên Proteus                  |
| `README.md`             | File giới thiệu tổng quan project                |

## Tài liệu báo cáo
File báo cáo chi tiết:
```text
Bao_Cao_NMTDH.pdf
```
Báo cáo trình bày chi tiết hơn về:
* Mục tiêu đề tài.
* Sơ đồ khối hệ thống.
* Nguyên lý hoạt động.
* Thiết kế mạch.
* Chương trình điều khiển.
* Giao diện giám sát.
* Kết quả thực nghiệm.
