/* -*- Mode: C++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */
/*
 * This file is part of the LibreOffice project.
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 * This file incorporates work covered by the following license notice:
 *
 *   Licensed to the Apache Software Foundation (ASF) under one or more
 *   contributor license agreements. See the NOTICE file distributed
 *   with this work for additional information regarding copyright
 *   ownership. The ASF licenses this file to you under the Apache
 *   License, Version 2.0 (the "License"); you may not use this file
 *   except in compliance with the License. You may obtain a copy of
 *   the License at http://www.apache.org/licenses/LICENSE-2.0 .
 */

#include <kvswitches.hxx>

#include <o3tl/string_view.hxx>
#include <sal/macros.h>

#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>

namespace
{

// The environment variable of each switch and the name it goes by in the line
// KV_LO_SWITCHES_ECHO prints, in the order of sc::KvSwitch.
struct KvSwitchDesc
{
    const char* mpEnvName;
    const char* mpEchoName;
};

constexpr KvSwitchDesc aKvSwitchDesc[] = {
    { "KV_LO_FUSED_SUMPRODUCT",    "fused_sumproduct" },
    { "KV_LO_FAST_COMPARE",        "fast_compare" },
    { "KV_LO_FINITE_CACHE",        "finite_cache" },
    { "KV_LO_EXPORT_NO_LAYOUT",    "export_no_layout" },
    { "KV_LO_NOTE_SINGLE_CONVERT", "note_single_convert" },
    { "KV_LO_EXT_RANGE_DEDUP",     "ext_range_dedup" },
};

constexpr size_t nKvSwitchCount = SAL_N_ELEMENTS(aKvSwitchDesc);

static_assert( nKvSwitchCount == static_cast<size_t>(sc::KvSwitch::SwitchCount));

/** Says whether a value of a switch's environment variable asks for it to be
    off. Only 0, off, false and no, in any case, do; everything else, and in
    particular a variable that is not set, leaves the switch on. */
bool lcl_isOff( const char* pValue)
{
    if (!pValue)
        return false;
    const std::string_view aValue(pValue);
    return aValue == "0" || o3tl::equalsIgnoreAsciiCase( aValue, "off")
        || o3tl::equalsIgnoreAsciiCase( aValue, "false")
        || o3tl::equalsIgnoreAsciiCase( aValue, "no");
}

/** Prints the state of every switch to stderr when KV_LO_SWITCHES_ECHO is set,
    so that a test can see which way the switches route. */
void lcl_echoSwitches( const bool* pOn)
{
    const char* pEcho = std::getenv("KV_LO_SWITCHES_ECHO");
    if (!pEcho || lcl_isOff(pEcho))
        return;
    std::string aLine("kv-fork switches:");
    for (size_t i = 0; i < nKvSwitchCount; ++i)
    {
        aLine += ' ';
        aLine += aKvSwitchDesc[i].mpEchoName;
        aLine += pOn[i] ? "=1" : "=0";
    }
    aLine += '\n';
    fputs( aLine.c_str(), stderr);
}

/** The state of every switch. */
struct KvSwitchState
{
    bool maOn[nKvSwitchCount];
};

/** Looks at the environment once. */
KvSwitchState lcl_readSwitches()
{
    KvSwitchState aState;
    for (size_t i = 0; i < nKvSwitchCount; ++i)
        aState.maOn[i] = !lcl_isOff( std::getenv( aKvSwitchDesc[i].mpEnvName));
    lcl_echoSwitches( aState.maOn);
    return aState;
}

/** The state, looked at in the environment at the first use: the local static
    is initialized once for the process, however many threads ask for a switch
    at the same time. */
const KvSwitchState& lcl_switches()
{
    static const KvSwitchState aState = lcl_readSwitches();
    return aState;
}

}

namespace sc
{

bool kvSwitchOn( KvSwitch eSwitch)
{
    return lcl_switches().maOn[static_cast<size_t>(eSwitch)];
}

}

/* vim:set shiftwidth=4 softtabstop=4 expandtab cinoptions=b1,g0,N-s cinkeys+=0=break: */
