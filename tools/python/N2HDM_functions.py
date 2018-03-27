import numpy as np

def index():
    return [
        "beta", "vSM", "vs",
        "L1", "L2", "L3", "L4", "L5", "L6", "L7", "L8",
        "m12sq", "m11sq", "m22sq", "mssq",
        "tbeta","mH1","mH2","mH3","mA","mHc","a1","a2","a3"]

def mixingmatrix(a1,a2,a3):
    c1 = np.cos(a1)
    c2 = np.cos(a2)
    c3 = np.cos(a3)
    s1 = np.sin(a1)
    s2 = np.sin(a2)
    s3 = np.sin(a3)

    R = np.array([[c1*c2, s1*c2, s2],
        [-(c1*s2*s3+s1*c3), c1*c3-s1*s2*s3, c2*s3],
        [-c1*s2*c3+s1*s3, -(c1*s3+s1*s2*c3), c2*c3]])
    assert np.allclose(np.dot(R,np.transpose(R)),np.identity(3)), "Mixing Matrix not unitary!"
    return R


def createpoint(tbeta,vs,m12sq,
    L1=np.nan,L2=np.nan,L3=np.nan,L4=np.nan,L5=np.nan,L6=np.nan, L7=np.nan, L8=np.nan,
    mH1=np.nan, mH2 =np.nan, mH3=np.nan, mA=np.nan, mHc=np.nan,
    a1=np.nan,a2=np.nan, a3=np.nan,
    vSM=246.21845810181634):

    beta = np.arctan(tbeta)
    if np.all(np.isfinite([mH1,mH2,mH3,mA,mHc,a1,a2,a3])):
        cb = np.cos(beta)
        sb = np.sin(beta)
        R = mixingmatrix(a1,a2,a3)
        mu = m12sq/sb/cb
        mHi = np.array([mH1,mH2,mH3])
        L1 = 1/(vSM**2*cb**2)*(-mu*sb**2+np.sum(mHi**2*R[:,0]**2))
        L2 = 1/(vSM**2*sb**2)*(-mu*cb**2+np.sum(mHi**2*R[:,1]**2))
        L3 = 1/vSM**2*(-mu+1/(sb*cb)*np.sum(mHi**2*R[:,0]*R[:,1])+2*mHc**2)
        L4 = 1/vSM**2*(mu+mA**2-2*mHc**2)
        L5 = 1/vSM**2*(mu-mA**2)
        L6 = 1/vs**2*np.sum(mHi**2*R[:,2]**2)
        L7 = 1/(vs*vSM*cb)*np.sum(mHi**2*R[:,0]*R[:,2])
        L8 = 1/(vs*vSM*sb)*np.sum(mHi**2*R[:,1]*R[:,2])

    v1 = np.cos(beta)*vSM
    v2 = np.sin(beta)*vSM

    m11sq = m12sq*tbeta-1/2.*(L1*v1**2+v2**2*(L3+L4+L5)+vs**2*L7)
    m22sq = m12sq/tbeta-1/2.*(L2*v2**2+v1**2*(L3+L4+L5)+vs**2*L8)
    mssq = -1/2.*(v1**2*L7+v2**2*L8+vs**2*L6)
    return [
        beta, vSM, vs,
        L1,L2,L3,L4,L5,L6,L7,L8,
        m12sq,m11sq,m22sq,mssq,
        tbeta,mH1,mH2,mH3,mA,mHc,a1,a2,a3
    ]

def process_df(df):
    return df

def categorize(df,kind,tol=1e-3):
    def vev(name):
        return np.abs(df[kind+name])>tol
    stable = df.fast_B==-2
    rd = (vev('vh1r0'))&(vev('vh2r0'))
    s = vev('vhsr0')
    cp = vev('vh2i0')
    cb = vev('vh2rp')
    return [
        [rd&np.invert(s|cp|cb|stable),{"label":r"normal $H$ vevs",'c':'C1'}],
        [rd&s&np.invert(cp|cb|stable),{"label":r"normal $H, S$ vevs",'c':'C2'}],
        [rd&cp&np.invert(s|cb|stable),{"label":r"CP-breaking $H$ vevs",'c':'C3'}],
        [rd&cp&s&np.invert(cb|stable),{"label":r"CP-breaking $H, S$ vevs",'c':'C4'}],
        [rd&cb&np.invert(s|cb|stable),{"label":r"$e$-breaking $H$ vevs",'c':'C5'}],
        [rd&cb&s&np.invert(cb|stable),{"label":r"$e$-breaking $H, S$ vevs",'c':'C6'}]]
