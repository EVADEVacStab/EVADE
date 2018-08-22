import numpy as np


def index():
    from pandaslha import slhakey_to_index
    blocks = ['MINPAR'] + ['SMINPUTS'] * 7 + ['GAUGE'] * 4 + ['HMIX'] * 9 + [
        'MSOFT'
    ] * 6 + ['YU'] * 10 + ['YD'] * 10 + ['YE'] * 10 + ['TU'] * 10 + [
        'TD'
    ] * 10 + ['TE'] * 10 + ['AU'] * 10 + ['AD'] * 10 + ['AE'] * 10 + [
        'MSQ2'
    ] * 10 + ['MSL2'] * 10 + ['MSD2'] * 10 + ['MSU2'] * 10 + ['MSE2'] * 10

    keys = [
        3, 1, 2, 3, 4, 5, 6, 7, 'Q', 1, 2, 3, 'Q', 1, 2, 3, 4, 10, 101, 102,
        103, 'Q', 1, 2, 3, 21, 22
    ] + [
        'Q', (1, 1), (1, 2), (1, 3), (2, 1), (2, 2), (2, 3), (3, 1), (3, 2),
        (3, 3)
    ] * 14

    return [slhakey_to_index(x) for x in zip(blocks, keys)]


def createpoint(tbeta,
                mu,
                mAsq=None,
                mHcsq=None,
                Tu3=None,
                Td3=None,
                Te3=None,
                At=None,
                Ab=None,
                Al=None,
                msusy=1000,
                M1=None,
                M2=None,
                M3=None,
                msq2=None,
                msl2=None,
                msd2=None,
                msu2=None,
                mse2=None):
    if M1 == None:
        M1 = msusy
    if M2 == None:
        M2 = msusy
    if M3 == None:
        M3 = msusy
    if msq2 == None:
        msq2 = [msusy**2] * 3
    if msl2 == None:
        msl2 = [msusy**2] * 3
    if msd2 == None:
        msd2 = [msusy**2] * 3
    if msu2 == None:
        msu2 = [msusy**2] * 3
    if mse2 == None:
        mse2 = [msusy**2] * 3
    if (Tu3 == None and At == None) or (Tu3 and At):
        raise TypeError("You have to specify either Tu3 or At.")
    if (Td3 == None and Ab == None) or (Td3 and Ab):
        raise TypeError("You have to specify either Td3 or Ab.")
    if (Te3 == None and Al == None) or (Te3 and Al):
        raise TypeError("You have to specify either Te3 or Al.")
    if (mAsq == None and mHcsq == None) or (mAsq and mHcsq):
        raise TypeError("You have to specify either mAsq or mHcsq.")

    beta = np.arctan(tbeta)
    v_ew = 246.21845810181634
    g1 = 3.61519199E-01
    g2 = 6.36751450E-01
    m_top = 144.5
    m_bot = 2.70
    m_tau = 0.804

    if Tu3 == None:
        Tu3 = At * m_top / v_ew * np.sqrt(2) / np.sin(beta)
    if At == None:
        At = Tu3 / (m_top / v_ew * np.sqrt(2) / np.sin(beta))
    if Td3 == None:
        Td3 = Ab * m_bot / v_ew * np.sqrt(2) / np.cos(beta)
    if Ab == None:
        Ab = Td3 / (m_bot / v_ew * np.sqrt(2) / np.cos(beta))
    if Te3 == None:
        Te3 = Al * m_tau / v_ew * np.sqrt(2) / np.cos(beta)
    if Al == None:
        Al = Te3 / (m_tau / v_ew * np.sqrt(2) / np.cos(beta))
    if mAsq == None:
        mAsq = mHcsq - 80.385**2

    return np.array([
        # MINPAR
        tbeta,
        # SMINPUTS
        1.27931489E+02,  # alpha_em^-1(MZ)^MSbar
        1.16639000E-05,  # G_mu [GeV^-2]
        1.19000000E-01,  # alpha_s(MZ)^MSbar
        9.11876000E+01,  # m_Z(pole)
        4.18000000E+00,  # m_b(m_b), MSbar
        1.73100000E+02,  # m_t(pole)
        1.77700000E+00,  # m_tau(pole)
        # GAUGE
        msusy,
        g1,  # g1
        g2,  # g2
        1.04060771E+00,  # g3
        # HMIX
        msusy,
        mu,
        tbeta,
        v_ew,
        mAsq,
        beta,
        mAsq * np.sin(beta) * np.cos(beta),
        np.cos(beta) * v_ew,
        np.sin(beta) * v_ew,
        # MSOFT
        msusy,
        M1,
        M2,
        M3,
        (4 * (-2 * mu**2 + mAsq) - np.cos(2 * beta) * (
            (g1**2 + g2**2) * v_ew**2 + 4 * mAsq)) / 8.,
        (4 * (-2 * mu**2 + mAsq) + np.cos(2 * beta) * (
            (g1**2 + g2**2) * v_ew**2 + 4 * mAsq)) / 8.,

        # YU
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        m_top / v_ew * np.sqrt(2) / np.sin(beta),
        # YD
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        m_bot / v_ew * np.sqrt(2) / np.cos(beta),
        # YE
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        m_tau / v_ew * np.sqrt(2) / np.cos(beta),
        # TU
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        Tu3,
        # TD
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        Td3,
        # TE
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        Te3,
        # AU
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        At,
        # AD
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        Ab,
        # AE
        msusy,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        0.,
        Al,
        # MSQ2
        msusy,
        msq2[0],
        0.,
        0.,
        0.,
        msq2[1],
        0.,
        0.,
        0.,
        msq2[2],
        # MSL2
        msusy,
        msl2[0],
        0.,
        0.,
        0.,
        msl2[1],
        0.,
        0.,
        0.,
        msl2[2],
        # MSD2
        msusy,
        msd2[0],
        0.,
        0.,
        0.,
        msd2[1],
        0.,
        0.,
        0.,
        msd2[2],
        # MSU2
        msusy,
        msu2[0],
        0.,
        0.,
        0.,
        msu2[1],
        0.,
        0.,
        0.,
        msu2[2],
        # MSE2
        msusy,
        mse2[0],
        0.,
        0.,
        0.,
        mse2[1],
        0.,
        0.,
        0.,
        mse2[2]
    ])


def tree_masssq(s):
    """
    Calculates the masses squared at the ew minimum. These are not normalized correctly! Only use to check for positivity.
    """
    import scipy.sparse
    import scipy.sparse.linalg
    import numpy as np
    massM = scipy.sparse.coo_matrix(((
        s['HMIX_1']**2 + (
            (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2) / 8. -
        (np.cos(2 * s['HMIX_10']) *
         (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2) / 4. +
        s['MSOFT_22'], -(np.sin(2 * s['HMIX_10']) * (
            (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2 +
            4 * s['HMIX_4'])) / 8.,
        -(np.sin(2 * s['HMIX_10']) * (
            (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2 +
            4 * s['HMIX_4'])) / 8., s['HMIX_1']**2 + (
                (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2) / 8. +
        (np.cos(2 * s['HMIX_10']) *
         (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2) / 4. +
        s['MSOFT_21'], s['HMIX_1']**2 +
        (np.cos(2 * s['HMIX_10']) *
         (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2) / 8. +
        s['MSOFT_21'],
        np.cos(s['HMIX_10']) * np.sin(s['HMIX_10']) * s['HMIX_4'],
        s['HMIX_1']**2 +
        (np.cos(2 * s['HMIX_10']) * s['GAUGE_1']**2 * s['HMIX_3']**2) / 8. +
        (s['GAUGE_2']**2 * s['HMIX_3']**2) / 8. + s['MSOFT_21'],
        (np.sin(2 * s['HMIX_10']) *
         (s['GAUGE_2']**2 * s['HMIX_3']**2 + 4 * s['HMIX_4'])) / 8.,
        (-(np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
           (s['GAUGE_1']**2 - 3 * s['GAUGE_2']**2 + 6 * s['YU_3_3']**2)) + 6 *
         (4 * s['MSQ2_3_3'] + s['HMIX_3']**2 * s['YU_3_3']**2)) / 24.,
        (s['HMIX_3'] * (np.sin(s['HMIX_10']) * s['TU_3_3'] + np.cos(
            s['HMIX_10']) * s['HMIX_1'] * s['YU_3_3'])) / np.sqrt(2),
        (-(np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
           (s['GAUGE_1']**2 + 3 * s['GAUGE_2']**2 - 6 * s['YD_3_3']**2)) + 6 *
         (4 * s['MSQ2_3_3'] + s['HMIX_3']**2 * s['YD_3_3']**2)) / 24.,
        (s['HMIX_3'] * (np.cos(s['HMIX_10']) * s['TD_3_3'] + np.sin(
            s['HMIX_10']) * s['HMIX_1'] * s['YD_3_3'])) / np.sqrt(2),
        (s['HMIX_3'] * (np.sin(s['HMIX_10']) * s['TU_3_3'] + np.cos(
            s['HMIX_10']) * s['HMIX_1'] * s['YU_3_3'])) / np.sqrt(2),
        s['MSU2_3_3'] + (s['HMIX_3']**2 * s['YU_3_3']**2) / 4. +
        (np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
         (2 * s['GAUGE_1']**2 - 3 * s['YU_3_3']**2)) / 12.,
        (s['HMIX_3'] * (np.cos(s['HMIX_10']) * s['TD_3_3'] + np.sin(
            s['HMIX_10']) * s['HMIX_1'] * s['YD_3_3'])) / np.sqrt(2),
        s['MSD2_3_3'] + (s['HMIX_3']**2 * s['YD_3_3']**2) / 4. -
        (np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
         (s['GAUGE_1']**2 - 3 * s['YD_3_3']**2)) / 12.,
        (np.sin(2 * s['HMIX_10']) *
         (s['GAUGE_2']**2 * s['HMIX_3']**2 + 4 * s['HMIX_4'])) / 8.,
        s['HMIX_1']**2 -
        (np.cos(2 * s['HMIX_10']) * s['GAUGE_1']**2 * s['HMIX_3']**2) / 8. +
        (s['GAUGE_2']**2 * s['HMIX_3']**2) / 8. + s['MSOFT_22'], s['HMIX_1']**2
        - (np.cos(2 * s['HMIX_10']) * s['GAUGE_1']**2 * s['HMIX_3']**2) / 8. +
        (s['GAUGE_2']**2 * s['HMIX_3']**2) / 8. + s['MSOFT_22'],
        -(np.sin(2 * s['HMIX_10']) *
          (s['GAUGE_2']**2 * s['HMIX_3']**2 + 4 * s['HMIX_4'])) / 8.,
        -(np.sin(2 * s['HMIX_10']) *
          (s['GAUGE_2']**2 * s['HMIX_3']**2 + 4 * s['HMIX_4'])) / 8.,
        s['HMIX_1']**2 +
        (np.cos(2 * s['HMIX_10']) * s['GAUGE_1']**2 * s['HMIX_3']**2) / 8. +
        (s['GAUGE_2']**2 * s['HMIX_3']**2) / 8. + s['MSOFT_21'],
        np.cos(s['HMIX_10']) * np.sin(s['HMIX_10']) * s['HMIX_4'], s['HMIX_1']
        **2 - (np.cos(2 * s['HMIX_10']) *
               (s['GAUGE_1']**2 + s['GAUGE_2']**2) * s['HMIX_3']**2) / 8. +
        s['MSOFT_22'],
        (-(np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
           (s['GAUGE_1']**2 - 3 * s['GAUGE_2']**2 + 6 * s['YU_3_3']**2)) + 6 *
         (4 * s['MSQ2_3_3'] + s['HMIX_3']**2 * s['YU_3_3']**2)) / 24.,
        (s['HMIX_3'] * (np.sin(s['HMIX_10']) * s['TU_3_3'] + np.cos(
            s['HMIX_10']) * s['HMIX_1'] * s['YU_3_3'])) / np.sqrt(2),
        (s['HMIX_3'] * (np.sin(s['HMIX_10']) * s['TU_3_3'] + np.cos(
            s['HMIX_10']) * s['HMIX_1'] * s['YU_3_3'])) / np.sqrt(2),
        s['MSU2_3_3'] + (s['HMIX_3']**2 * s['YU_3_3']**2) / 4. +
        (np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
         (2 * s['GAUGE_1']**2 - 3 * s['YU_3_3']**2)) / 12.,
        (-(np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
           (s['GAUGE_1']**2 + 3 * s['GAUGE_2']**2 - 6 * s['YD_3_3']**2)) + 6 *
         (4 * s['MSQ2_3_3'] + s['HMIX_3']**2 * s['YD_3_3']**2)) / 24.,
        (s['HMIX_3'] * (np.cos(s['HMIX_10']) * s['TD_3_3'] + np.sin(
            s['HMIX_10']) * s['HMIX_1'] * s['YD_3_3'])) / np.sqrt(2),
        (s['HMIX_3'] * (np.cos(s['HMIX_10']) * s['TD_3_3'] + np.sin(
            s['HMIX_10']) * s['HMIX_1'] * s['YD_3_3'])) / np.sqrt(2),
        s['MSD2_3_3'] + (s['HMIX_3']**2 * s['YD_3_3']**2) / 4. -
        (np.cos(2 * s['HMIX_10']) * s['HMIX_3']**2 *
         (s['GAUGE_1']**2 - 3 * s['YD_3_3']**2)) / 12.),
                                     ((1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7,
                                       7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12,
                                       13, 13, 14, 14, 15, 15, 16, 16),
                                      (1, 2, 1, 2, 3, 12, 4, 9, 5, 7, 6, 8, 5,
                                       7, 6, 8, 4, 9, 10, 11, 10, 11, 3, 12,
                                       13, 14, 13, 14, 15, 16, 15,
                                       16)))).tocsr()
    eigvals = scipy.sparse.linalg.eigsh(massM, k=16, return_eigenvectors=False)
    return eigvals


def check_tree_masssq(s):
    from numpy import min
    if 'stable' in list(s):
        if s['stable'] == False:
            return s['stable']
    return min(tree_masssq(s)) > -1e-3


def stop_masssq(s):
    from numpy.linalg import eigvalsh
    return eigvalsh([[
        s['MSQ2_3_3'] + s['HMIX_103']**2 * s['YU_3_3']**2,
        s['HMIX_103'] * s['TU_3_3'] - s['HMIX_1'] * s['HMIX_102'] * s['YU_3_3']
    ], [
        s['HMIX_103'] * s['TU_3_3'] -
        s['HMIX_1'] * s['HMIX_102'] * s['YU_3_3'],
        s['MSU2_3_3'] + s['HMIX_103']**2 * s['YU_3_3']**2
    ]])


def sbot_masssq(s):
    from numpy.linalg import eigvalsh
    return eigvalsh([[
        s['MSQ2_3_3'] + s['HMIX_102']**2 * s['YD_3_3']**2,
        s['HMIX_102'] * s['TD_3_3'] - s['HMIX_1'] * s['HMIX_103'] * s['YD_3_3']
    ], [
        s['HMIX_102'] * s['TD_3_3'] -
        s['HMIX_1'] * s['HMIX_103'] * s['YD_3_3'],
        s['MSD2_3_3'] + s['HMIX_102']**2 * s['YD_3_3']**2,
    ]])

def stau_masssq(s):
    from numpy.linalg import eigvalsh
    return eigvalsh([[
        s['MSL2_3_3'] + s['HMIX_102']**2 * s['YE_3_3']**2,
        s['HMIX_102'] * s['TE_3_3'] - s['HMIX_1'] * s['HMIX_103'] * s['YE_3_3']
    ], [
        s['HMIX_102'] * s['TE_3_3'] -
        s['HMIX_1'] * s['HMIX_103'] * s['YE_3_3'],
        s['MSE2_3_3'] + s['HMIX_102']**2 * s['YE_3_3']**2,
    ]])

def resum_delta_b(s):
    """
    Performs a resummation of the bottom Yukawa coupling. 
    Returns false if the required squark masses are negative.
    Formula from hep-ph/9402253.
    """
    from math import log, pi
    import numpy as np

    def Ii(a, b, c):
        if abs(c) < 1e-10:
            return log(a**2 / b**2) / (a**2 - b**2)
        else:
            return (a**2 * b**2 * log(a**2 / b**2) + b**2 * c**2 * log(
                b**2 / c**2) + c**2 * a**2 * log(c**2 / a**2)) / (
                    (a**2 - b**2) * (b**2 - c**2) * (a**2 - c**2))

    mst2 = stop_masssq(s)
    if np.min(mst2) < 0:
        return False
    mst = np.sqrt(mst2)

    msb2 = sbot_masssq(s)
    if np.min(msb2) < 0:
        return False
    msb = np.sqrt(msb2)
    corrfac = 1
    # take care of limits where the squarks are degenerate
    if abs(s['HMIX_1']) > 1e-3 or abs(s['TD_3_3']) > 1e-3:
        # alpha_3 = g_3^2/4pi
        corrfac += s['GAUGE_3']**2 / (
            6 * pi**2) * s['MSOFT_3'] * s['HMIX_1'] * s['MINPAR_3'] * Ii(
                msb[0], msb[1], s['MSOFT_3'])
    if abs(s['HMIX_1']) > 1e-3 or abs(s['TU_3_3']) > 1e-3:
        # y_t^1 because an additional power is in T_t
        # the Y_t from the reference is y_t^2/4pi
        corrfac += s['YU_3_3'] / (
            16 * pi**2) * s['HMIX_1'] * s['TU_3_3'] * s['MINPAR_3'] * Ii(
                mst[0], mst[1], s['HMIX_1'])
    return s['YD_3_3'] / corrfac

#%%
from math import pi
3.61519199E-01**2/4./pi

#%%

def resum_delta_tau(s):
    """
    Performs a resummation of the tau Yukawa coupling. 
    Returns false if the required stau masses are negative.
    Formula from hep-ph/9402253.
    """
    from math import log, pi
    import numpy as np

    def Ii(a, b, c):
        if abs(c) < 1e-10:
            return log(a**2 / b**2) / (a**2 - b**2)
        else:
            return (a**2 * b**2 * log(a**2 / b**2) + b**2 * c**2 * log(
                b**2 / c**2) + c**2 * a**2 * log(c**2 / a**2)) / (
                    (a**2 - b**2) * (b**2 - c**2) * (a**2 - c**2))

    mst2 = stau_masssq(s)
    if np.min(mst2) < 0:
        return False
    mst = np.sqrt(mst2)

    corrfac = 1
    # take care of limits where the staus are degenerate
    if abs(s['HMIX_1']) > 1e-3 or abs(s['TE_3_3']) > 1e-3:
        # alpha_1 = g_1^2/4pi
        corrfac += s['GAUGE_1']**2 / (
            4 * pi)**2 * s['MSOFT_1'] * s['HMIX_1'] * s['MINPAR_3'] * Ii(
                mst[0], mst[1], s['MSOFT_1'])
    return s['YE_3_3'] / corrfac

def process_df(df, delta_b=True, delta_tau=True, check_masses=True):
    df['stable'] = True
    if delta_b:
        df['YD_33_resum'] = df.apply(resum_delta_b, axis=1)
        df.loc[df['YD_33_resum'] == False, 'stable'] = False
        df.loc[df['YD_33_resum'] != False, 'YD_3_3'] = df.loc[
            df['YD_33_resum'] != False, ('YD_33_resum')]
        del df['YD_33_resum']
    if delta_tau:
        df['YE_33_resum'] = df.apply(resum_delta_tau, axis=1)
        df.loc[df['YE_33_resum'] == False, 'stable'] = False
        df.loc[df['YE_33_resum'] != False, 'YE_3_3'] = df.loc[
            df['YE_33_resum'] != False, ('YE_33_resum')]
        del df['YE_33_resum']
    if check_masses:
        df['stable'] = df['stable'] & df.apply(check_tree_masssq, axis=1)
    dffinal = df.loc[df['stable'], :].reset_index(drop=True)
    del dffinal['stable']
    return dffinal


def categorize(df, kind, tol=1e-3):
    def vev(name):
        return np.abs(df[kind + name]) > tol

    stable = np.zeros(df.index.size, dtype=bool)
    if kind == 'fast_' or kind == 'deep_':
        stable = df.fast_B == -2
    h = (vev('vhur0')) & (vev('vhdr0'))
    t = (vev('vulr3')) & (vev('vurr3'))
    b = (vev('vdlr3')) & (vev('vdrr3'))
    l = (vev('velr3')) & (vev('verr3'))
    v = (vev('vvlr3'))
    return [[
        h & t & np.invert(b | l | v | stable), {
            "label": r"$H,\tilde{t}$ vevs",
            'c': 'C1'
        }
    ], [
        h & b & np.invert(t | l | v | stable), {
            'label': r"$H,\tilde{b}$ vevs",
            'c': 'C0'
        }
    ], [
        h & b & t & np.invert(l | v | stable), {
            'label': r"$H,\tilde{t},\tilde{b}$ vevs",
            'c': 'C3'
        }
    ], [
        h & l & np.invert(t | b | v | stable), {
            'label': r"$H,\tilde{\tau}$ vevs",
            'c': 'C2'
        }
    ], [
        h & l & v & np.invert(t | b | stable), {
            'label': r"$H,\tilde{\tau},\tilde{\nu}$ vevs",
            'c': 'C4'
        }
    ], [
        h & np.invert(t | b | l | v | stable), {
            'label': r"$H$ vevs",
            'c': 'C5'
        }
    ]]
