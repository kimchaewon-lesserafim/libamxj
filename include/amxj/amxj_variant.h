/****************************************************************************
**
** Copyright (c) 2020 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/

#if !defined(__VARIANT_JSON_H__)
#define __VARIANT_JSON_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <unistd.h>

#ifndef __YAJL_GEN_H__
#error "Missing include <yajl/yajl_gen.h>"
#endif

#ifndef __AMXC_VARIANT_TYPE_H__
#error "Missing include <amxc/amxc_variant_type.h>"
#endif

typedef enum _amxj_reader_state_t {
    amxj_reader_start = 0,
    amxj_reader_start_verify,
    amxj_reader_parsing,
    amxj_reader_done,
    amxj_reader_fail
} amxj_reader_state_t;

#define AMXC_VAR_NAME_JSON "jstring_t"
#define AMXC_VAR_ID_JSON amxc_var_get_type_id_from_name(AMXC_VAR_NAME_JSON)

typedef struct _variant_json_t variant_json_t;

yajl_gen amxj_get_json_gen(const amxc_var_t* const jvar);

int amxj_reader_new(variant_json_t** reader);
ssize_t amxj_read(variant_json_t* const reader, int fd);
amxc_var_t* amxj_reader_result(variant_json_t* const reader);
amxj_reader_state_t amxj_reader_get_state(const variant_json_t* const reader);
void amxj_reader_delete(variant_json_t** reader);

int amxj_writer_new(variant_json_t** writer, const amxc_var_t* const var);
ssize_t amxj_write(variant_json_t* const writer, int fd);
void amxj_writer_delete(variant_json_t** writer);

int amxj_jstring_to_var(amxc_var_t* const var, const char* jstring);

const char* amxc_var_get_const_jstring_t(const amxc_var_t* const var);
int amxc_var_set_jstring_t(amxc_var_t* const var, const char* const val);


#ifdef __cplusplus
}
#endif

#endif // __VARIANT_JSON_H__
