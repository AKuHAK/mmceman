#ifndef MMCE_CMDS_H
#define MMCE_CMDS_H

#include <tamtypes.h>

#define MMCE_ID 0x8B
#define MMCE_RESERVED 0xFF
#define MMCE_REPLY_CONST 0xAA

enum mmce_cmds {
    MMCE_CMD_PING = 0x1,
    MMCE_CMD_GET_STATUS,
    MMCE_CMD_GET_CARD,
    MMCE_CMD_SET_CARD,
    MMCE_CMD_GET_CHANNEL,
    MMCE_CMD_SET_CHANNEL,
    MMCE_CMD_GET_GAMEID,
    MMCE_CMD_SET_GAMEID,
    MMCE_CMD_RESET,
    MMCE_CMD_SET_CARD_CHANNEL,
    MMCE_SETTINGS_ACK_WAIT_CYCLES,
    MMCE_SETTINGS_SET_ALARMS,
    MMCE_CMD_DBG_IO = 0x70,
};

//Capabilities, answered by newer firmware to the reserved byte of PING
//(older firmware answers 0x00). High nibble = signature.
#define MMCE_CAPS_SIGNATURE_MASK 0xF0
#define MMCE_CAPS_SIGNATURE 0xD0
#define MMCE_CAP_DBG_IO     0x01
#define MMCE_CAP_GETFREE    0x02

//MMCE_CMD_DBG_IO: one SIO2 transfer is 7 + wlen + rmax bytes
#define MMCE_DBG_IO_MAX     248
#define MMCE_DBG_IO_RMAX    120
#define MMCE_DBG_FLAG_HOST_OPEN 0x01

enum mmce_cmds_fs {
    MMCE_CMD_FS_OPEN = 0x40,
    MMCE_CMD_FS_CLOSE = 0x41,
    MMCE_CMD_FS_READ = 0x42,
    MMCE_CMD_FS_WRITE = 0x43,
    MMCE_CMD_FS_LSEEK = 0x44,
    MMCE_CMD_FS_IOCTL = 0x45,
    MMCE_CMD_FS_REMOVE = 0x46,
    MMCE_CMD_FS_MKDIR = 0x47,
    MMCE_CMD_FS_RMDIR = 0x48,
    MMCE_CMD_FS_DOPEN = 0x49,
    MMCE_CMD_FS_DCLOSE = 0x4a,
    MMCE_CMD_FS_DREAD = 0x4b,
    MMCE_CMD_FS_GETSTAT = 0x4c,
    MMCE_CMD_FS_CHSTAT = 0x4d,
    MMCE_CMD_FS_RENAME = 0x4e,
    MMCE_CMD_FS_LSEEK64 = 0x53,
    MMCE_CMD_FS_DEVCTL = 0x54,
    MMCE_CMD_FS_READ_SECTOR = 0x58,
};

//MMCE_CMD_FS_DEVCTL subcommands and status byte
enum mmce_fs_devctl_sub {
    MMCE_FS_DEVCTL_GETFREE = 0x01,
};

enum mmce_fs_devctl_status {
    MMCE_FS_DEVCTL_OK = 0x00,
    MMCE_FS_DEVCTL_BUSY = 0x01,
    MMCE_FS_DEVCTL_ERROR = 0x02,
    MMCE_FS_DEVCTL_UNSUPPORTED = 0x03,
};

//devctl codes for MMCE_CMD_FS_DEVCTL: (command << 8) | subcommand
enum mmce_devctl {
    //buf: struct mmce_fs_free_space. Returns 0, -EAGAIN while the card is
    //still counting free clusters (ask again), or -EIO / -ENOTSUP.
    MMCE_DEVCTL_GETFREE = (MMCE_CMD_FS_DEVCTL << 8) | MMCE_FS_DEVCTL_GETFREE,

    //Debug console on the card's USB port. arg: bytes to send (any length),
    //buf: room for bytes typed on the host. Returns the number of bytes put
    //in buf (bits 0-15) | MMCE_DBG_FLAG_* << 16, -ENOTSUP if the firmware
    //lacks the command (nothing is sent to it), -EIO on a failed transfer.
    MMCE_DEVCTL_DBG_IO = (MMCE_CMD_DBG_IO << 8) | 0x01,
    //Returns the capability byte from PING (0 for older firmware), -EIO.
    MMCE_DEVCTL_CAPS = (MMCE_CMD_DBG_IO << 8) | 0x02,
};

struct mmce_fs_free_space {
    u64 total;          //volume size in bytes
    u64 free;           //free bytes
    u32 cluster_size;   //bytes per cluster
    u32 reserved;
};

enum mmce_cmds_ioctl {
    MMCE_CMD_IOCTL_GET_FD = 0x80,
};

//Called through devctl
int mmce_cmd_ping(void);
int mmce_cmd_get_caps(void);
int mmce_cmd_dbg_io(const u8 *wr, int wlen, u8 *rd, int rmax, int *flags);
int mmce_cmd_get_status(void);
int mmce_cmd_get_card(void);
int mmce_cmd_set_card(u8 type, u8 mode, u16 num);
int mmce_cmd_get_channel(void);
int mmce_cmd_set_channel(u8 mode, u16 num);
int mmce_cmd_get_gameid(void *ptr);
int mmce_cmd_set_gameid(void *ptr);
int mmce_cmd_reset(void);
int mmce_cmd_set_card_channel(u8 type, u16 card, u16 chan);
int mmce_cmd_fs_getfree(struct mmce_fs_free_space *out);

#endif
