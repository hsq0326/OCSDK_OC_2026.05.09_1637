#ifndef __PARSE_H__
#define __PARSE_H__

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

bool um_check_hexstr(const char* hexstr);
size_t um_hex_str_to_bytes(const char *hex_str, size_t hex_len, uint8_t *bytes);
size_t um_bytes_to_hex_str(const uint8_t *bytes, size_t bytes_len, char *hex_str, size_t hex_str_len);
size_t um_process_escape_chars(const char *input, size_t input_len, uint8_t *output);
/**
 * @brief 将ASCII字符串转换为十六进制字符串
 * @param input 输入ASCII字符串（允许包含'\0'，需与input_len配合使用）
 * @param input_len 输入字符串长度
 * @param out_hex 输出缓冲区（若为NULL，则通过out_len返回所需长度）
 * @param out_len 输入时为缓冲区大小，输出时为实际写入长度（含终止符）
 * @return 0成功，-1输入非法，-2缓冲区不足
 */
 int ascii_to_hex(const char* input, size_t input_len, char* out_hex, size_t* out_len);

 /**
 * Converts a hexadecimal string to its ASCII representation
 * @param hex_str Input hexadecimal string (must be NULL-terminated)
 * @param output Buffer to store the ASCII output
 * @param output_len Length of the output buffer
 * @return 0 on success, -1 on invalid input, -2 if output buffer too small
 */
 int hex_to_ascii(const char* input, size_t input_len, char* output, size_t* output_len);

 /**
 * @brief 将整数转换为字符串
 * @param num 输入整数
 * @param str 输出字符串
 */
 void int_to_string(int num, char* str);
 #endif
