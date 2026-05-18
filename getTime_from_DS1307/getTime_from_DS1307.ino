#include <Wire.h>
#include "RTClib.h"

// Khởi tạo đối tượng rtc
RTC_DS1307 rtc;

// Mảng chứa tên các ngày trong tuần (tùy chọn để in ra cho đẹp)
char daysOfTheWeek[7][12] = {"Chu Nhat", "Thu 2", "Thu 3", "Thu 4", "Thu 5", "Thu 6", "Thu 7"};

void setup () {
  Serial.begin(115200);

  // Khởi động giao tiếp I2C và RTC
  if (! rtc.begin()) {
    Serial.println("Loi: Khong tim thay module RTC DS1307!");
    Serial.flush();
    while (1) delay(10); // Dừng chương trình nếu không có RTC
  }

  if (! rtc.isrunning()) {
    Serial.println("RTC hien dang khong hoat dong, tien hanh cap nhat thoi gian!");
    
    // Dòng này sẽ lấy thời gian của máy tính lúc bạn nhấn nút "Upload" code để nạp vào DS1307.
    // Sau khi nạp xong lần đầu, module có pin CR2032 sẽ tự nhớ giờ.
    // Lần sau nạp lại, bạn có thể comment (thêm //) dòng này lại.
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    
    // Nếu bạn muốn cài đặt một giờ thủ công, dùng cú pháp sau (Năm, Tháng, Ngày, Giờ, Phút, Giây)
    // rtc.adjust(DateTime(2024, 5, 20, 15, 30, 0)); 
  }
}

void loop () {
  // Lấy dữ liệu thời gian hiện tại từ RTC
  DateTime now = rtc.now();

  // In ra Serial Monitor
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(" (");
  Serial.print(daysOfTheWeek[now.dayOfTheWeek()]);
  Serial.print(") ");
  
  // Xử lý in số 0 ở trước nếu giờ/phút/giây nhỏ hơn 10 (ví dụ 09:05:02)
  if (now.hour() < 10) Serial.print('0');
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  
  if (now.minute() < 10) Serial.print('0');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  
  if (now.second() < 10) Serial.print('0');
  Serial.print(now.second(), DEC);
  Serial.println();

  // Chờ 1 giây rồi đọc lại
  delay(1000);
}