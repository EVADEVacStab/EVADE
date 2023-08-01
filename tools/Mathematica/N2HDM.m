name = "N2HDM";

Phi1 = {{1/Sqrt[2] (vh1rp + I vh1ip)}, {1/Sqrt[2] (vh1r0 + I*vh1i0)}};
Phi2 = {{1/Sqrt[2] (vh2rp + I vh2ip)}, {1/Sqrt[2] (vh2r0 + I*vh2i0)}};
PhiS = vhsr0;
V = ComplexExpand[m11sq ConjugateTranspose[Phi1].Phi1
		+ m22sq ConjugateTranspose[Phi2].Phi2
		- m12sq (ConjugateTranspose[Phi1].Phi2 + ConjugateTranspose[Phi2].Phi1)
		+ 1/2 mssq PhiS^2
		+ L1/2 (ConjugateTranspose[Phi1].Phi1)^2
		+ L2/2 (ConjugateTranspose[Phi2].Phi2)^2
		+ L3 ConjugateTranspose[Phi1].Phi1*ConjugateTranspose[Phi2].Phi2
		+ L4 ConjugateTranspose[Phi1].Phi2*ConjugateTranspose[Phi2].Phi1
		+ L5/2 ((ConjugateTranspose[Phi1].Phi2)^2 + (ConjugateTranspose[Phi2].Phi1)^2)
		+ L6/8 PhiS^4
		+ L7/2 (ConjugateTranspose[Phi1].Phi1) PhiS^2
		+ L8/2 (ConjugateTranspose[Phi2].Phi2) PhiS^2][[1,1]];

fields = {vh1r0, vh1i0, vh2r0, vh2i0, vhsr0, vh1rp, vh1ip, vh2rp, vh2ip};
parameters = {beta, vSM, vs, L1, L2, L3, L4, L5, L6, L7, L8, m12sq, m11sq, m22sq, mssq};
parameterMassDims = {0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2};
ewvacuum = {vh1r0 -> Cos[beta]*vSM + vh1r0, vh2r0 -> Sin[beta]*vSM + vh2r0, vhsr0 -> vs + vhsr0};

generateN2HDM[]:= generateModel[name,V,fields,parameters,ewvacuum]
generatePythonN2HDM[]:= generatePythonModel[name,V,fields,parameters,parameterMassDims,ewvacuum]
