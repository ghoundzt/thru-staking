# Thru Staking & Yield Vault Smart Contract

A high-performance on-chain token staking vault and yield distribution contract built for **Thru AlphaNet (ThruVM RISC-V)** using the native C SDK.

## Deployment Details

- **Architecture:** RV64 (RISC-V 64-bit)
- **Compiler:** `riscv64-unknown-elf-gcc` + `picolibc`
- **Network:** Thru AlphaNet

## Instruction Set & Opcodes

| Opcode | Instruction | Expected Payload Format | Description |
|---|---|---|---|
| `0x00` | `OP_PING` | `[0x00]` | Contract health check |
| `0x01` | `OP_STAKE` | `[0x01, amount: 8B, duration: 4B]` | Locks token into the vault |
| `0x02` | `OP_UNSTAKE` | `[0x02, amount: 8B]` | Withdraws principal tokens |
| `0x03` | `OP_CLAIM_REWARD` | `[0x03, pool_id: 2B]` | Claims accumulated yield |
| `0x04` | `OP_EMERGENCY_WITHDRAW` | `[0x04, confirm_flag: 1B]` | Instant withdrawal with penalty |

## Build & Deploy

```bash
make clean
make -j
thru uploader upload staking_v1 build/thruvm/bin/thru_staking_c.bin
