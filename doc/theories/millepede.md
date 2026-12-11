## Millepede algorithm

Millepede algorithm is used for reducing the dimension of the Hessian matrix if the objective function has the following prerequisites:

@anchor list_pre_req

1. Parameters can be categorized into one set of parameter group @f$\mathbf{p}@f$, called **global parameters** and other sets of parameter groups @f$\mathbf{q}_k@f$, called **local parameters**.
2. Each data point @f$(x_0, x_1, \ldots, x_n)@f$ is concerned with the global parameters and only _one_ local parameter group, i.e. the objective function for each data point must be expressed as @f$\mathcal{F}_n(\mathbf{x}, \mathbf{p}, \mathbf{q}_k)@f$. Parameters from different local parameter are not mixed with each other.
3. Only the updates on global parameters are necessary.

The resulting dimension of the factor matrix has only @f$n_p \times n_p@f$, which is independent of the number of tracks used in the calibration. The trade-off of this dimension reduction is that the step update of the global parameters cannot be obtained by just one inversion of the Hessian matrix, but rather a factor matrix calculated via a summation process of all tracks.

### Dimension reduction

The parameter update of the equation @f$\eqref{eq:hessian}@f$ can be adjusted with the introduction of local and global parameters:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    \nabla^2 \mathcal{F}(\mathbf{p}, \mathbf{q}^0, \dots, \mathbf{q}^l) \delta(\mathbf{p}, \mathbf{q}^0, \dots, \mathbf{q}^l)= -\nabla\mathcal{F}(\mathbf{p}, \mathbf{q}^0, \dots, \mathbf{q}^l)
    \label{eq:obj_mille}

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

The first-order and the second-order derivative @f$\nabla@f$ applies to all parameters @f$(\mathbf{p}, \mathbf{q}^1, \ldots, \mathbf{q}^m)@f$. Since the local parameters from different track are not mixed, the whole objective function can be partitioned into the summation of @f$l@f$ individual functions for each track:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    \mathcal{F}(\mathbf{p}, \mathbf{q}_0, \dots, \mathbf{q}_l) = \sum^l_k \mathcal{F}^k(\mathbf{p}, \mathbf{q}^k)

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

If @ref list_pre_req "prerequisites" are met, it's possible to transform equation @f$\eqref{eq:obj_mille}@f$ into another equation which only updates the global parameter @f$\mathbf{p}@f$, where the dimension of the factor matrix is only equal to the number of global parameters and independent of number of tracks. The derivation of this transformation is delayed to next section and the resulting equation can be expressed as:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{
    \mathcal{C} \, \delta\mathbf{p} = - \mathbf{g}
    \label{eq:milleEq}
\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

The _factor matrix_ @f$\mathcal{C}@f$ and the right-hand side vector @f$\mathbf{g}@f$ are expressed as a summation over all events:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align}{

    \mathcal{C} &:=  \sum^l_k \mathcal{C}_k^1 - G_k \mathcal{\Gamma}_k^{-1} G_k^{\dagger} \label{eq:factorMat}\\
    \mathbf{g} &:= \sum^l_k (\mathbf{g_1} - G_k \mathcal{\Gamma}_k^{-1} \mathbf{g_2} )
    \label{eq:rhsVec}

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

where the three matrices can be expressed

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align*}{

    \mathcal{C}_k^1 &= 
    \begin{bmatrix}\dfrac{\partial^2\mathcal{F}^k}{\partial p_i \partial p_{i'}}
    \end{bmatrix}_{ii',\,n_p \times n_p}
    \\
    \mathcal{\Gamma}_k &=
    \begin{bmatrix}
    \dfrac{\partial^2\mathcal{F}^k}{\partial q_j \partial q_{j'}}
    \end{bmatrix}_{jj',\,n_q \times n_q}
    \\
    G_k &=
    \begin{bmatrix}
    \dfrac{\partial^2\mathcal{F}^k}{\partial p_i \partial q_j}
    \end{bmatrix}_{ij,\,n_p \times n_q} \\
    \mathbf{g_1} &=\begin{bmatrix}
    \dfrac{\partial \mathcal{F}}{\partial p_i}
    \end{bmatrix}_{i,\,n_p \times 1} \\
    \mathbf{g_2} &=\begin{bmatrix}
    \dfrac{\partial \mathcal{F}}{\partial q_j}
    \end{bmatrix}_{j,\,n_q \times 1}
\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

Here the indices @f$i@f$ and @f$i'@f$ represent the row or column indices for global parameters with range @f$[0, n_p)@f$ whereas @f$j@f$ or @f$j'@f$ represent the row or column indices for local parameters with range @f$[n_p, n_p + n_q)@f$. The first index occurred at the denominator represents the row index.

Thus, the factor matrix @f$\mathcal{C}@f$ needed to be inverted in the end is constructed track by track from the terms relating both Hessian matrix of global parameters and the inversion of the Hessian matrix of local parameters.

### Derivation

### Millepede on explicit calibration equation

If the calibration equation can be expressed in an explicit form, as is shown in equation @f$\eqref{eq:cal}@f$, the local parameters would just be the track related parameters representing its orientation and offset. Thus, all track have a fixed number of local parameters, @f$n_q@f$.

The total objective function would be the summation of the objective functions defined in equation @f$\eqref{eq:basic_obj}@f$ for each track.

#### Factor matrices and RHS vector

By using the first-order and the second-order derivatives of such objective function in equation @f$\eqref{eq:first_deriv}@f$ and @f$\eqref{eq:first_deriv}@f$, the factor matrices in equation @f$\eqref{eq:factorMat}@f$ become:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align*}{

    \mathcal{C}_k^1 &=  
    - \sum_{k'}^m
    \begin{bmatrix}
    \dfrac{x^{k'k}_i x^{k'k}_{i'}}{(\sigma^{k'k})^2}
    \end{bmatrix}_{ii',\,n_p \times n_p}\\
    \mathcal{\Gamma}_k &=
    \sum_{k'}^m
    \begin{bmatrix}
    \dfrac{x^{k'k}_j x^{k'k}_{j'}}{(\sigma^{k'k})^2}
    \end{bmatrix}_{jj',\,n_q \times n_q}\\
    G_k &=
    -\sum_{k'}^m
    \begin{bmatrix}
    \dfrac{x^{k'k}_i x^{k'k}_j}{(\sigma^{k'k})^2}
    \end{bmatrix}_{ij,\,n_p \times n_q}
\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

It should be explained that here the index @f$k@f$ represents the track index, @f$k'@f$ represents the data point index along the track and subscript index @f$i@f$ (or @f$i'@f$) and @f$j@f$ (or @f$j'@f$) represent the global and local parameter index respectively in the calibration equation of the data point. Thus value @f$x^{k'k}_i@f$ represents the coefficient value for @f$i@f$-th global parameter at @f$k'@f$-th equation (data point) when analyzing @f$k@f$-th track.

Similarly, the RHS vector can be expressed as:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    \mathbf{g} = 
    \begin{bmatrix}
        \sum_k^m \dfrac{\left(y^k - \sum^n_{i'} (x^k_{i'} p_{i'})\right)x^k_i}{(\sigma^k)^2}
    \end{bmatrix}_{i}

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

### Millepede on implicit calibration equation

In many cases, a clean separation of the global and local parameters isn't possible in an explicit equation. For example, if equation @f$\eqref{eq:trackeq1}@f$ becomes:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation*}{

    y_\text{track} = g_a \cdot y_\text{meas} + g_b

\f}

<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

the whole calibration relation between the two observables become:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    0 = a \cdot x_\text{meas} + b - g_a \cdot y_\text{meas} - g_b
    \label{eq:impli_eq_ex}

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

By moving @f$y_\text{meas}@f$ to one side of the equation, the other side of the equation ends up a division between a global and local parameter, making the equation non-linear and not applicable for millepede algorithm.

On the other hand, observables from the experimental data all have error values and one is not more special than the other. Therefore, an implicit equation is more general to represent the calibration relations in most experiments.

With the separation of local and global parameters, the implicit calibration relation can be reformed as:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    f(\mathbf{x}, \mathbf{p}, \mathbf{y}, \mathbf{q}) = \sum_i^{n_g} x_i \cdot  p_i + \sum_j^{n_l} y_j \cdot q_j

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

where @f$\mathbf{x}@f$ are observables in the multiplication of global parameters @f$\mathbf{p}@f$, and @f$\mathbf{y}@f$ are observables of local parameters @f$\mathbf{q}@f$. @f$n_g@f$ and @f$n_l@f$ are the number of global parameters and local parameters for one track.

#### Example

In case of the detector shown in @ref fig_track "figure 1" with 50 modules and each module follows has the calibration equation shown in @f$\eqref{eq:impli_eq_ex}@f$. Then, the number of global parameters and local parameters for one track are:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align*}{

    n_g &= 50\\
    n_l &= 2\\

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

The x and y observables are

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align*}{

    x_i &= 
    \begin{cases}
    -y_\text{meas} & i = 2k, \quad k \in \mathbb{Z} \\
    -1 & i = 2k + 1, \quad k \in \mathbb{Z}
    \end{cases} \\
    y_0 &= x_\text{meas} \\
    y_1 &= 1
\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

#### Factor matrices and RHS vector

The three matrices used to construct the factor matrix in equation @f$\eqref{eq:factorMat}@f$ can be evaluated using the first- and second-order derivatives shown in equations @f$\eqref{eq:impli_first_order}@f$ and @f$\eqref{eq:impli_second_order}@f$. The matrix @f$\mathcal{C}_k^1@f$ can be expressed as:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    \mathcal{C}^1 =  
    \begin{bmatrix}
    \delta_{ii'}\cdot \lambda^p_i + \sum_k^m ( \hat{x}^k_i + x^k_i) (\hat{x}^k_{i'} + x^k_{i'})
    \end{bmatrix}_{ii',\,n_p \times n_p}

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

The expression of @f$\mathcal{C}^2@f$ is more complicated as the distances to true values also become local parameters:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    \mathcal{\Gamma} = 
    \begin{bmatrix}
        \mathcal{M}_{11} & \mathcal{M}_{12} & \mathcal{M}_{13} \\
        \mathcal{M}_{12} & \mathcal{M}_{22} & \mathcal{M}_{23} \\
        \mathcal{M}_{13} & \mathcal{M}_{23} & \mathcal{M}_{33} \\
    \end{bmatrix}\\

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

Here the square matrix is partitioned into three rows and columns of block matrices. The first row or column relates to the local parameter in the calibration equation. The second row or column relates to the distance parameters for global parameter coefficients while the third relates to local parameter coefficients. From the second derivatives of the ODR regression shown in equation @f$\eqref{eq:impli_second_order}@f$, the diagonal matrix blocks can be expressed as:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align}{

    \mathcal{M}_{11} &=
    \begin{bmatrix}
        \delta_{jj'} \lambda^q_j + \eta \sum^m_k (\hat{y}_j^k + y_j^k)(\hat{y}_{j'}^k + y_{j'}^k)
    \end{bmatrix}_{jj'} \notag\\
    \mathcal{M}_{22} &= 
    \begin{bmatrix}
        \delta_{ii'}\delta_{kk'} \left(\lambda^x_{ik} + \frac{1}{(\sigma_i^k)^2} \right) + \delta_{kk'} \eta p_i p_{i'}
    \end{bmatrix}_{(i, k)(i', k')} \notag\\
    \mathcal{M}_{33} &= 
    \begin{bmatrix}
        \delta_{jj'}\delta_{kk'} \left(\lambda^y_{jk} + \frac{1}{(\sigma_j^k)^2} \right) + \delta_{kk'} \eta q_j q_{j'}
    \end{bmatrix}_{(j, k)(j', k')} \\

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

Define the summation term @f$\mathcal{S}@f$ for each entry point:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation}{

    \mathcal{S}^k = \sum^{n_p}_{i'} p_{i'} (\hat{x}^k_{i'} + x^k_{i'}) + \sum^{n_q}_{j'} q_{j'} (\hat{y}^k_{j'} + y^k_{j'})
    
\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

The off-diagonal matrix blocks in @f$\mathcal{\Gamma}@f$ can be expressed as

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align}{

    \mathcal{M}_{12} &=
    \begin{bmatrix}
        \eta \hat{p}_{i'} (\hat{y}_j^{k'} + y_j^{k'})
    \end{bmatrix}_{j(i',k')} \notag \\
    \mathcal{M}_{13} &= 
    \begin{bmatrix}
        \delta_{jj'} \eta \mathcal{S}^{k'} + \eta \hat{q}_{j'} (\hat{y}_j^{k'} + y_j^{k'})
    \end{bmatrix}_{j(j', k')} \notag \\
    \mathcal{M}_{23} &= 
    \begin{bmatrix}
        \delta_{kk'} \eta \hat{p}_i \hat{q}_{j'}
    \end{bmatrix}_{(i, k)(j', k')} \\

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

The off-diagonal matrix block @f$G@f$ in equation @f$\eqref{eq:factorMat}@f$ can be similarly partitioned into three parts:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{equation*}{

    G = 
    \begin{bmatrix}
        \mathcal{G}_1 & \mathcal{G}_2 & \mathcal{G}_3
    \end{bmatrix}\\

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

Those matrix blocks relate to the second-order derivative between the global parameters and local parameters, global coefficient distances and local coefficient distances respectively and can be expressed as:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align}{

    \mathcal{G}_1 &=
    \begin{bmatrix}
        \eta \sum^m_k (\hat{x}_i^k + x_i^k)(\hat{y}_j^k + y_j^k)
    \end{bmatrix}_{ij} \notag \\
    \mathcal{G}_2 &= 
    \begin{bmatrix}
        \delta_{ii'} \eta \mathcal{S}^{k'} + \eta p_{i'} (\hat{x}_i^{k'} + x_i^{k'})
    \end{bmatrix}_{i(i', k')} \notag \\
    \mathcal{G}_3 &= 
    \begin{bmatrix}
         \eta q_{j'} (\hat{x}_i^{k'} + x_i^{k'})
    \end{bmatrix}_{i(j', k')} \\

\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

The @f$\mathbf{g}_1@f$ and @f$\mathbf{g}_2@f$ in the RHS vector of equation @f$\eqref{eq:rhsVec}@f$, relating to the first-order derivatives, can be expressed as:

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align*}{

    \mathbf{g_1} &= 
    \begin{bmatrix}
        \lambda^p_i (\hat{p}_i - p_i ) + \eta \sum^m_k \mathcal{S}^k (\hat{x}^k_i + x^k_i)
    \end{bmatrix}_{i} \\
    \mathbf{g_2} &= 
    \begin{bmatrix}
        \mathbf{d}_1 \\
        \mathbf{d}_2 \\
        \mathbf{d}_3
    \end{bmatrix}
\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->

where

<!-- prettier-ignore-start -->
<!-- LTeX: enabled=false -->
\f{align*}{

    \mathbf{d}_1 &=
    \begin{bmatrix}
        \lambda^q_j q_j + \eta \sum^m_k \mathcal{S}^k (\hat{y}^k_j + y^k_j)
    \end{bmatrix}_{j} \\
    \mathbf{d}_2 &=
    \begin{bmatrix}
        \lambda^x_{ik} \hat{x}^k_i + \dfrac{\hat{x}^k_i}{(\sigma^k_i)^2} + \eta \mathcal{S}^k \hat{p}_i
    \end{bmatrix}_{(i, k)} \\
    \mathbf{d}_3 &=
    \begin{bmatrix}
        \lambda^y_{jk} \hat{y}^k_j + \dfrac{\hat{y}^k_j}{(\sigma^k_j)^2} + \eta \mathcal{S}^k \hat{q}_j
    \end{bmatrix}_{(j, k)}
\f}
<!-- LTeX: enabled=true -->
<!-- prettier-ignore-end -->
