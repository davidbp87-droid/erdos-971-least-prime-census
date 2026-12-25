// Erdős #971 finite census: for each d<=D, p(a,d) for all a coprime to d.
// Output CSV rows: d,phi,maxp,argmax_a,counts for c in {0,0.1,0.25,0.5,1,2}
// where count_c = #{a: p(a,d) > (1+c)*phi(d)*log d}.
// Also prints FNV-1a64 digest over all (d,a,p) triples in order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

static uint64_t fnv = 1469598103934665603ULL;
static void fnv_u64(uint64_t x){ for(int i=0;i<8;i++){ fnv ^= (x>>(8*i))&0xff; fnv *= 1099511628211ULL; } }

int main(int argc,char**argv){
    int D = argc>1?atoi(argv[1]):2000;
    int PLIM = argc>2?atoi(argv[2]):20000000;
    const char* outpath = argc>3?argv[3]:NULL;
    // sieve primes up to PLIM (odd only)
    int half = PLIM/2;
    unsigned char* comp = calloc(half+1,1);
    for(int i=3;(long long)i*i<=PLIM;i+=2) if(!comp[i/2])
        for(long long j=1LL*i*i;j<=PLIM;j+=2LL*i) comp[j/2]=1;
    int* primes = malloc(sizeof(int)*(PLIM/10+100));
    int np=0; primes[np++]=2;
    for(int i=3;i<=PLIM;i+=2) if(!comp[i/2]) primes[np++]=i;
    free(comp);
    fprintf(stderr,"primes up to %d: %d\n",PLIM,np);
    // phi up to D
    int* phi = malloc(sizeof(int)*(D+1));
    for(int i=0;i<=D;i++) phi[i]=i;
    for(int i=2;i<=D;i++) if(phi[i]==i) for(int j=i;j<=D;j+=i) phi[j]-=phi[j]/i;
    FILE* out = outpath?fopen(outpath,"w"):stdout;
    if(!out){perror("fopen");return 1;}
    fprintf(out,"d,phi,maxp,argmax_a,c0,c01,c025,c05,c1,c2,minmargin\n");
    double cs[6]={0,0.1,0.25,0.5,1.0,2.0};
    int* found = malloc(sizeof(int)*(D+1));
    unsigned char* cop = malloc(D+1);
    for(int d=2; d<=D; d++){
        memset(found,0,sizeof(int)*(d));
        // coprime flags via gcd sieve: mark multiples of prime factors
        for(int a=0;a<d;a++) cop[a]=1;
        int t=d;
        for(int p=2;p*p<=t;p++){ if(t%p==0){ for(int a=0;a<d;a+=p) cop[a]=0; while(t%p==0)t/=p; } }
        if(t>1) for(int a=0;a<d;a+=t) cop[a]=0;
        cop[0]=0;
        int remaining=phi[d];
        for(int i=0;i<np && remaining>0;i++){
            int p=primes[i]; int r=p%d;
            if(cop[r] && !found[r]){ found[r]=p; remaining--; }
        }
        if(remaining>0){ fprintf(stderr,"INCOMPLETE d=%d remaining=%d (raise PLIM)\n",d,remaining); return 2; }
        int maxp=0,argmax=-1; long counts[6]={0};
        double base = phi[d]*log((double)d);
        double minmargin=1e300;
        for(int a=1;a<d;a++) if(cop[a]){
            int p=found[a];
            fnv_u64((uint64_t)d); fnv_u64((uint64_t)a); fnv_u64((uint64_t)p);
            if(p>maxp){maxp=p;argmax=a;}
            for(int k=0;k<6;k++){
                double thr=(1.0+cs[k])*base;
                if(p>thr) counts[k]++;
                double mg=fabs(p-thr); if(mg<minmargin)minmargin=mg;
            }
        }
        fprintf(out,"%d,%d,%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%.6g\n",
            d,phi[d],maxp,argmax,counts[0],counts[1],counts[2],counts[3],counts[4],counts[5],minmargin);
    }
    if(outpath) fclose(out);
    printf("D=%d FNV1A64=%016llx\n",D,(unsigned long long)fnv);
    return 0;
}
