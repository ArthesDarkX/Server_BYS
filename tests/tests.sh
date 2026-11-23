echo "--------------------"
echo "Тест ФТ-01"
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-02"
clients/client_uint16_t_uncorrect_password -H SHA256 -S s
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-03"
clients/client_uint16_t_uncorrect_login -H SHA256 -S s
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-04"
clients/client_uint16_t -H MD5 -S s
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-05"
clients/client_uint16_t -H SHA224 -S s
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-06"
clients/client_uint16_t -H SHA256 -S c
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-07"
clients/client_int16_t -H SHA256 -S s
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-08"
clients/client_int64_t -H SHA256 -S s
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-09"
clients/client_float -H SHA256 -S s
clients/client_uint16_t -H SHA256 -S s
echo "--------------------"
echo "Тест ФТ-10"
clients/client_double -H SHA256 -S s
clients/client_uint16_t -H SHA256 -S s

echo "--------------------"
echo "Тест НФТ-01"
for i in {1..150}; do clients/client_uint16_t -H SHA256 -S s; done
echo "--------------------"
echo "Тест НФТ-02"
for i in {1..12}; do date +%T; clients/client_uint16_t -H SHA256 -S s; sleep 15m; done
echo "--------------------"
echo "Тест НФТ-03"
clients/client_uint16_t -H SHA256 -S s
clients/client_float -H SHA256 -S s
clients/client_int64_t -H SHA256 -S s
clients/client_int16_t -H SHA256 -S s
