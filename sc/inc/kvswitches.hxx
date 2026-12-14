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

#pragma once

#include <scdllapi.h>

namespace sc
{

/** The optimisations of the kv-fork branch that can be switched off at run
    time.

    Each of them decides how long something takes, never what comes out, so a
    switch is there to compare the two ways on one build, and to get the way the
    code worked before the optimisation back without another build when
    something goes wrong.

    The environment variable of a switch is looked at the first time any of them
    is asked for, once for the whole process. Unset, or any value other than 0,
    off, false and no (in any case), means the optimisation is on, so a
    misspelled value cannot turn one off without saying so.
    KV_LO_SWITCHES_ECHO=1 asks for the state of all switches to be printed to
    stderr at that first look. */
enum class KvSwitch
{
    /** KV_LO_FUSED_SUMPRODUCT, off: SUMPRODUCT() builds the matrix product and
        sums it, as it did before the product was summed without being built. */
    FusedSumProduct,
    /** KV_LO_FAST_COMPARE, off: comparing a matrix with a single value goes
        through CompareFunc() and evaluate() for every element again. */
    FastCompare,
    /** KV_LO_FINITE_CACHE, off: every formula sweeps the numbers of a factor
        for an error or an infinity again, although the matrix has answered
        that question once already. */
    FiniteCache,
    /** KV_LO_EXPORT_NO_LAYOUT, off: a document is laid out before the text
        portions of its paragraphs are read on export, as it was before they
        were read without laying it out. */
    ExportNoLayout,
    /** KV_LO_NOTE_SINGLE_CONVERT, off: the text of a cell note is converted
        into an Excel string twice on export, as it was before the comment
        record took the string of the textbox record. */
    NoteSingleConvert,
    /** KV_LO_EXT_RANGE_DEDUP, off: every reference to an external range
        registers the range as used again on xlsx export, as it did before a
        registration that is identical to an earlier one was skipped. */
    ExtRangeDedup,

    SwitchCount
};

/** Says whether a kv-fork optimisation is on. */
SC_DLLPUBLIC bool kvSwitchOn( KvSwitch eSwitch);

} // namespace sc

/* vim:set shiftwidth=4 softtabstop=4 expandtab cinoptions=b1,g0,N-s cinkeys+=0=break: */
