#include "py/obj.h"
#include "py/stream.h"
#include "py/mphal.h"

typedef struct _sys_stdio_obj_t {
    mp_obj_base_t base;
    int fd;
} sys_stdio_obj_t;

enum {
    STDIO_FD_IN = 0,
    STDIO_FD_OUT = 1,
    STDIO_FD_ERR = 2,
};

STATIC mp_uint_t stdio_read(mp_obj_t self_in, void *buf, mp_uint_t size, int *errcode) {
    sys_stdio_obj_t *self = MP_OBJ_TO_PTR(self_in);
    if (self->fd != STDIO_FD_IN) {
        *errcode = MP_EPERM;
        return MP_STREAM_ERROR;
    }
    for (mp_uint_t i = 0; i < size; ++i) {
        ((byte *)buf)[i] = mp_hal_stdin_rx_chr();
    }
    return size;
}

STATIC mp_uint_t stdio_write(mp_obj_t self_in, const void *buf, mp_uint_t size, int *errcode) {
    sys_stdio_obj_t *self = MP_OBJ_TO_PTR(self_in);
    if (self->fd == STDIO_FD_OUT || self->fd == STDIO_FD_ERR) {
        mp_hal_stdout_tx_strn_cooked(buf, size);
        return size;
    }
    *errcode = MP_EPERM;
    return MP_STREAM_ERROR;
}

STATIC mp_uint_t stdio_ioctl(mp_obj_t self_in, mp_uint_t request, uintptr_t arg, int *errcode) {
    (void)self_in;
    (void)request;
    (void)arg;
    *errcode = MP_EINVAL;
    return MP_STREAM_ERROR;
}

STATIC const mp_rom_map_elem_t stdio_locals_dict_table[] = {
    { MP_ROM_QSTR(MP_QSTR_read), MP_ROM_PTR(&mp_stream_read_obj) },
    { MP_ROM_QSTR(MP_QSTR_write), MP_ROM_PTR(&mp_stream_write_obj) },
    { MP_ROM_QSTR(MP_QSTR_close), MP_ROM_PTR(&mp_identity_obj) },
};
STATIC MP_DEFINE_CONST_DICT(stdio_locals_dict, stdio_locals_dict_table);

STATIC const mp_stream_p_t stdio_stream_p = {
    .read = stdio_read,
    .write = stdio_write,
    .ioctl = stdio_ioctl,
    .is_text = true,
};

STATIC MP_DEFINE_CONST_OBJ_TYPE(
    stdio_type,
    MP_QSTR_object,
    MP_TYPE_FLAG_ITER_IS_STREAM,
    protocol, &stdio_stream_p,
    locals_dict, &stdio_locals_dict
    );

const sys_stdio_obj_t mp_sys_stdin_obj = {{&stdio_type}, STDIO_FD_IN};
const sys_stdio_obj_t mp_sys_stdout_obj = {{&stdio_type}, STDIO_FD_OUT};
const sys_stdio_obj_t mp_sys_stderr_obj = {{&stdio_type}, STDIO_FD_ERR};
