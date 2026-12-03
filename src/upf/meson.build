# Copyright (C) 2019 by Sukchan Lee <acetcom@gmail.com>

# This file is part of xcn.

# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

upf_conf = configuration_data()

upf_headers = ('''
    ifaddrs.h
    net/ethernet.h
    net/if.h
    net/if_dl.h
    netinet/in.h
    netinet/ip.h
    netinet/ip6.h
    netinet/ip_icmp.h
    netinet/icmp6.h
    sys/ioctl.h
    sys/socket.h
'''.split())

foreach h : upf_headers
    if cc.has_header(h)
        define = 'HAVE_' + h.underscorify().to_upper()
        upf_conf.set(define, 1)
    endif
endforeach

if have_func_kqueue
    upf_conf.set('HAVE_KQUEUE', 1)
endif

libmemif_dep = cc.find_library('memif',
    required : get_option('upf_memif'),
    dirs : ['/usr/local/lib'])
if libmemif_dep.found()
    if not cc.has_header('libmemif.h', args : '-I/usr/local/include')
        error('libmemif library found but libmemif.h is missing')
    endif
    upf_conf.set('HAVE_LIBMEMIF', 1)
endif

ioam_option = get_option('upf_ioam')
ioam_archive = join_paths(meson.current_source_dir(), 'ioam', 'libuspioam.a')
ioam_enabled = false
if ioam_option != 'disabled'
    if meson.version().version_compare('>=0.53.0')
        ioam_enabled = import('fs').is_file(ioam_archive)
    else
        ioam_enabled = run_command(python3, '-c',
            'import os, sys; sys.exit(not os.path.isfile(sys.argv[1]))',
            ioam_archive).returncode() == 0
    endif
    if ioam_option == 'enabled' and not ioam_enabled
        error('UPF IOAM requires the static library at ' + ioam_archive)
    endif
endif
upf_conf.set('HAVE_USPIOAM', ioam_enabled ? 1 : 0)

configure_file(output : 'upf-config.h', configuration : upf_conf)

libupf_sources = files('''
    rule-match.h
    event.h
    timer.h
    metrics.h
    context.h
    upf-sm.h
    gtp-path.h
    pfcp-path.h
    n4-build.h
    n4-handler.h
    n3-memif.h
    n6-memif.h
    dataplane.h
    rate-stats.h
    rate-snapshot.h

    rule-match.c
    init.c
    metrics.c
    event.c
    timer.c
    context.c
    upf-sm.c
    pfcp-sm.c
    gtp-path.c
    pfcp-path.c
    n4-build.c
    n4-handler.c
    n3-memif.c
    n6-memif.c
    dataplane.c
    rate-stats.c
    rate-snapshot.c
'''.split())

ioam_deps = []
if ioam_enabled
    libupf_sources += files('ioam/mark.c', 'ioam/mark.h', 'ioam/ioam_mark_api.h')
    ioam_deps += [declare_dependency(link_args : [ioam_archive])]
endif

libtins_dep = dependency('libtins',
    version: ['>=3.4'],
    fallback: ['libtins', 'libtins_dep'])

libarp_nd = static_library('arp_nd',
    sources : files('''
      arp-nd.cpp
      arp-nd.h
    '''.split()),
    dependencies : libtins_dep,
    install : false)
libarp_nd_dep = declare_dependency(
    link_with : libarp_nd,
    dependencies : libtins_dep)

libupf = static_library('upf',
    sources : libupf_sources,
    dependencies : [
        libmetrics_dep,
        libpfcp_dep,
        libtun_dep,
        libarp_nd_dep,
        libmemif_dep,
    ],
    install : false)

libupf_dep = declare_dependency(
    link_with : libupf,
    dependencies : [
        libmetrics_dep,
        libpfcp_dep,
        libtun_dep,
        libarp_nd_dep,
        libmemif_dep,
    ] + ioam_deps)

upf_sources = files('''
    app.c
    ../main.c
'''.split())

executable('xcn-upfd',
    sources : upf_sources,
    c_args : '-DDEFAULT_CONFIG_FILENAME="@0@/upf.yaml"'.format(xcn_sysconfdir),
    include_directories : srcinc,
    dependencies : libupf_dep,
    install_rpath : libdir,
    install : true)

xcnctl_exe = executable('xcnctl',
    sources : files('upfctl.c', 'inspect.c', 'ue-events-cli.c'),
    c_args : ['-fno-fast-math', '-std=gnu11'],
    dependencies : [libsbi_openapi_dep, libcurl_dep],
    install : true)
