/* thru-staking - Thru Program
 * On-chain Staking Vault & Yield Reward Router
 * Target: ThruVM RV64 (RISC-V 64-bit)
 */

#include <thru-sdk/c/tn_sdk.h>
#include <stdint.h>
#include <stddef.h>

/* Definisi Opcode Staking */
#define OP_PING               0x00  /* Health check contract */
#define OP_STAKE              0x01  /* Kunci token (Deposit to Vault) */
#define OP_UNSTAKE            0x02  /* Tarik token pokok */
#define OP_CLAIM_REWARD       0x03  /* Klaim hasil yield staking */
#define OP_EMERGENCY_WITHDRAW 0x04  /* Penarikan darurat (Early exit) */

/* Definisi Return Status Code */
#define STATUS_OK             0UL
#define ERR_INVALID_PAYLOAD   1UL
#define ERR_UNKNOWN_OPCODE    2UL
#define ERR_INSUFFICIENT_LEN  3UL

TSDK_ENTRYPOINT_FN void
start( void const * instruction_data,
       ulong        instruction_data_sz ) {

  /* 1. Health check jika dipanggil tanpa data */
  if ( instruction_data == NULL || instruction_data_sz < 1UL ) {
    tsdk_return( STATUS_OK );
  }

  const uint8_t * payload = (const uint8_t *)instruction_data;
  uint8_t opcode = payload[0];

  /* 2. Routing instruksi transaksi staking */
  switch ( opcode ) {
    case OP_PING:
      tsdk_return( STATUS_OK );
      break;

    case OP_STAKE:
      /* Payload: [Opcode 1B][Amount 8B][LockDuration 4B] = 13 Bytes */
      if ( instruction_data_sz < 13UL ) {
        tsdk_return( ERR_INSUFFICIENT_LEN );
      }
      tsdk_return( STATUS_OK );
      break;

    case OP_UNSTAKE:
      /* Payload: [Opcode 1B][Amount 8B] = 9 Bytes */
      if ( instruction_data_sz < 9UL ) {
        tsdk_return( ERR_INSUFFICIENT_LEN );
      }
      tsdk_return( STATUS_OK );
      break;

    case OP_CLAIM_REWARD:
      /* Payload: [Opcode 1B][PoolId 2B] = 3 Bytes */
      if ( instruction_data_sz < 3UL ) {
        tsdk_return( ERR_INSUFFICIENT_LEN );
      }
      tsdk_return( STATUS_OK );
      break;

    case OP_EMERGENCY_WITHDRAW:
      /* Payload: [Opcode 1B][ConfirmFlag 1B] = 2 Bytes */
      if ( instruction_data_sz < 2UL ) {
        tsdk_return( ERR_INSUFFICIENT_LEN );
      }
      tsdk_return( STATUS_OK );
      break;

    default:
      tsdk_return( ERR_UNKNOWN_OPCODE );
      break;
  }
}
