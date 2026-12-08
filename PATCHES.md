# Wine patches

`build.sh` applies every file in `patches/` to the giang17/wine checkout before it configures, and
adds the files to the source archive it ships. A build that carries patches is named `-p<n>`, where
`n` counts the commits that changed `patches/`. Each section below says what would make the patch
unnecessary, and a probe in `probes/` tells when it has: the Patches workflow builds giang17/wine
without the patches, and `probes/check.sh` fails, naming the patch, once a probe finds the failure
gone.

Before a patch is written or changed, compare `upstream-commit` with the head of giang17's
`d2d1-dcomp-11.0`: a newer head may fix the failure itself, retire an existing patch, or no longer
take the patches as they stand.

## crypt32-cert-only-pfx.patch

Upstream Wine [0b66fb09](https://gitlab.winehq.org/wine/wine/-/commit/0b66fb0932fb8b32e59f06740fbf2e9fd0590422)
and [986f9b66](https://gitlab.winehq.org/wine/wine/-/commit/986f9b66de3dffe26d339a607cbaf421baa5710a),
both in Wine 11.4, applied in that order.

**Failure.** `PFXImportCertStore` refuses a PKCS#12 blob that holds certificates but no private
key; Windows accepts one. Wine 11.0's `open_cert_store` requires
`gnutls_pkcs12_simple_parse` to return a key, and with none it fails ("The requested data were not
available").

iZotope's licences are such blobs. iZotope Product Portal fails to activate a product with
"Response Validation Failed", and a plug-in authorised elsewhere still loads as unauthorised, so
Vinyl shows only its "Trial Mode" card.

**Patch.** The first commit imports a certificate-only blob into the store. The second checks the
blob's MAC before it is parsed, as Windows does.

**When it can go.** When giang17's `d2d1-dcomp-11.0` is rebased onto Wine 11.4 or later.
`probes/pfx-cert-only.c` imports a certificate-only PKCS#12 that `check.sh` makes with OpenSSL:
today Wine refuses it.
