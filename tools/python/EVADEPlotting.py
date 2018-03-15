import matplotlib.pyplot as plt
import pandas as pd
import numpy as np
import sys
sys.path.insert(0,"/home/jonasw/EVADE/tools/python")
import MSSM_functions as MSSM

def plotStability(ax,df,x,y,plotsettings):
    long_lived = df.fast_B>460
    med_lived = (df.fast_B>380)&(df.fast_B<460)
    short_lived = (df.fast_B>0)&(df.fast_B<380)
    tachyonic = (df.fast_B==0)
    stable = df.fast_B==-2
    error = (df.fast_B<0)&(df.fast_B!=-2)
    if np.any(stable):
        ax.scatter(df[stable][x],df[stable][y],c="C2",label="stable",**plotsettings)
    if np.any(long_lived):
        ax.scatter(df[long_lived][x],df[long_lived][y],c="C0",label=r"$\tau>10^3T_H$",**plotsettings)
    if np.any(med_lived):
        ax.scatter(df[med_lived][x],df[med_lived][y],c="C1",label=r"$\tau\approx T_H$",**plotsettings)
    if np.any(short_lived):
        ax.scatter(df[short_lived][x],df[short_lived][y],c="C3",label=r"$\tau<10^{-3}T_H$",**plotsettings)
    if np.any(tachyonic):
        ax.scatter(df[tachyonic][x],df[tachyonic][y],c="C4",label="tachyonic",**plotsettings)
    if np.any(error):
        ax.scatter(df[error][x],df[error][y],c="C6",label="ERROR",**plotsettings)

def plotMinimum(ax,df,x,y,categorize,kind,plotsettings):
    for index,(name,key) in enumerate(categorize(df,kind).items()):
        if(np.any(key)):
            ax.scatter(df[key][x],df[key][y],label=name,c='C'+str(index),**plotsettings)
