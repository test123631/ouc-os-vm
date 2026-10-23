#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/riscv.h"
#include "user/user.h"

uint64
main(uint64 argc, char *argv[])
{
  if(argc != 2){
    printf("usage: uvmlookup <virtual_address>\n");
    exit(1);
  }

  // 解析十六进制字符串
  uint64 va = 0;
  char *s = argv[1];
  if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
  while(*s){
    uint64 digit;
    char c = *s;
    if(c >= '0' && c <= '9') digit = c - '0';
    else if(c >= 'a' && c <= 'f') digit = c - 'a' + 10;
    else if(c >= 'A' && c <= 'F') digit = c - 'A' + 10;
    else break;
    va = va * 16 + digit;
    s++;
  }

  uint64 pte_val = 0;
  
  // 调用系统调用
  uint64 pa = vmlookup(va, &pte_val);

  // 打印头部信息
  printf("=== OUC uvmlookup ===\n");
  printf("query VA    : 0x%lx\n", va);

  if(pa == 0){
    printf("VA 0x%lx: not mapped\n", va);
  } else {
    // 根据示例，计算 offset (va 的低12位)
    uint64 offset = va & 0xFFF;
    
    printf("VA          : 0x%lx\n", va);
    printf("PTE         : 0x%lx\n", pte_val);
    printf("PA page     : 0x%lx\n", pa);
    printf("offset      : 0x%lx\n", offset);
    printf("PA          : 0x%lx\n", pa + offset);
  }
  
  exit(0);
}