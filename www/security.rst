.. -*- mode: rst -*-
.. This text is in reStucturedText format, so it may look a bit odd.
.. See https://docutils.sourceforge.net/rst.html for details.

=======================
GraphicsMagick Security
=======================

Background
----------

.. _`SSRF` : https://cwe.mitre.org/data/definitions/918.html
.. _`OSS-Fuzz` : https://github.com/google/oss-fuzz
.. _`Coverity` : https://scan.coverity.com/projects/graphicsmagick
.. _`-fanalyzer` : https://developers.redhat.com/articles/2024/04/03/improvements-static-analysis-gcc-14-compiler
.. _`scan-build` : https://clang.llvm.org/docs/analyzer/user-docs/CommandLineUsage.html#scan-build

Security is a very important consideration for
GraphicsMagick. GraphicsMagick is tested for memory and undefined
behavior issues every day via Google's `OSS-Fuzz`_, source code is
routinely submitted for analysis by `Coverity`_, and analyzed locally
via Clang's `scan-build`_, GCC's `-fanalyzer`_ feature, as well as
private build testing using Clang's ASAN/UBSAN and valgrind's
'memcheck'.  The goal is for GraphicsMagick to be naturally secure
within the bounds of the resource limits which have been configured.

GraphicsMagick may be used to open files and URLs produced by an
untrusted party.  Given a suitable weakness (which we make every
effort to prevent), an intentionally constructed file might be able to
cause the software to crash, leak memory, request huge amounts of
memory, run forever, or in the worst case execute arbitrary code,
including shell code.  GraphicsMagick is very powerful and complex
software supporting many capabilities and so untrusted parties should
never be allowed to submit arbitrary requests into it.

GraphicsMagick may include the ability to access arbitrary URLs as
well as local image, font, and SVG files.  The SVG renderer may
support read access to network-based URLs as well as local files
according to the SVG specification.  Since URLs and local file paths
may be included in SVG files, untrusted SVG files may create a Server
Side Request Forgery (`SSRF`_) vulnerability since URL requests are
performed by the computer executing the SVG, which may be in a realm
of trust (e.g. inside the firewall and able to access "localhost"
addresses).

The `-comment`, `-draw`, `-format`, and `-label` utility options
support a `@filename` syntax to incorporate any readable file on the
system as a convenience to the user.  If text from an untrusted source
(e.g. a web page) is allowed to supply these options, then they may be
used to read arbitrary files, creating a potential security hazard.

The GraphicsMagick project is continually striving to eliminate
conditions in the software which might pose a risk for its users while
not constraining what its users may do with the software.

Reporting Issues
----------------

.. _`GraphicsMagick Security`: mailto:bobjfriesenhahn@gmail.com

.. _`GraphicsMagick Bug Tracker`: https://sourceforge.net/p/graphicsmagick/bugs/

If you become aware of a serious security issue with GraphicsMagick,
then it may be addressed by email directly to the GraphicsMagick
maintainers or to the `GraphicsMagick Security`_ mail address.  More
minor issues are best addressed via the `GraphicsMagick Bug Tracker`_
at SourceForge.  Please remember to set the bug to 'private' if you
use the SourceForge bug tracker or else someone may acquire a zero-day
exploit from your report!  We will set the bug to 'public' as soon as
a remedy has been made available.

Reporting an issue will allow us to fix it so that future releases of
the software won't suffer from the problem.

The current state of free software is that security-sensitive free
software projects have been undergoing automated testing by machines
(and sometimes that might be hundreds of machines).  Machines do not
need to work at a day job, take care of families, rest, or eat, but we
do.  Any bug report which comes with a patch or changeset to fix the
problem is greatly appreciated and helps to move the project forward.

The remedy available to us is to submit a changeset to the
GraphicsMagick Mercurial repository, and include the changes in the
next release.  Regardless of how an issue becomes known to us, the
issue will become public knowledge as soon as we commit a fix to the
source code repository.  Only in exceedingly rare and dire
circumstances (e.g a previously-unknown zero-day shell exploit) might
we do anything different.

GraphicsMagick does not currently author and submit CVEs. Development
resources are limited, and the process associated with CVEs requires
time and attention which is not currently available.  Debian and
openSUSE have authored CVEs pertaining to GraphicsMagick.


Safe Use Of The Software
------------------------

.. _`graphicsmagick-announce` : https://lists.sourceforge.net/lists/listinfo/graphicsmagick-announce
.. _`Container` : https://en.wikipedia.org/wiki/Operating-system-level_virtualization
.. _`FreeBSD Jail` : https://www.freebsd.org/doc/en_US.ISO8859-1/books/handbook/jails.html
.. _`Solaris Zone` : https://illumos.org/man/5/zones
.. _`chrooted` : https://en.wikipedia.org/wiki/Chroot

You are the first line of defense when it comes to GraphicsMagick
security!

If you are operating a server which supports file uploads from
untrusted users, or delivered via a network protocol such as http,
ftp, or email, then you should take steps to assure that a problem
with opening/processing the file does not place the whole server at
risk.  These are steps which can be taken:

1. Subscribe to the `graphicsmagick-announce`_ mailing list so that
   you are informed about new GraphicsMagick releases or special
   security bulletins.

2. Make sure that GraphicsMagick is up to date as reported on the
   GraphicsMagick web site.  Don't simply trust that packages from
   your operating system vendor are kept up to date or are updated to
   include security fixes.  Keeping GraphicsMagick up to date might
   require that you compile GraphicsMagick yourself from source code.

3. Execute the software in a `Container`_, `FreeBSD Jail`_, `Solaris
   Zone`_, or `chrooted`_ environment such that it can not cause harm
   to the system running it.

4. Execute the software as a least-privileged user (e.g. 'nobody').

5. Normalize input file names or any other external inputs so that
   they are under your control and not controlled by an untrusted
   party.  This should include any file name specifications, which may
   include arbitrary 'glob' patterns (wildcards) (requiring hours or
   days to complete if sufficiently close long file names exist), and
   options supporting a `@filename` syntax.

6. Enforce that uploaded files are passed to the expected reader.  For
   example, the uploaded file "file.jpg" is forced to be read by the
   JPEG reader (rather than a reader selected based on header magic
   testing) by using the file name "jpg:file.jpg".  If the file is not
   really what was indicated, then an error is reported.

   GraphicsMagick supports a great many file types and auto-detects
   many file types based on their content rather than file extension.
   The file which pretends to be an ordinary PNG or JPEG file might be
   something else entirely.  Note that even using independent file
   header testing may not be sufficient since it is possible to
   construct valid files with a header which appears to be several
   different types, but the first type which matches while testing the
   header will be selected.

7. Apply resource limits via the `-limit` option or the
   `MAGICK_LIMIT_*` environment variables (e.g. `export
   MAGICK_LIMIT_PIXELS=30Mp`, `export MAGICK_LIMIT_MEMORY=500Mb`).
   Also consider setting resource limits using the `ulimit` command.

8. Consider using the `MAGICK_CODER_STABILITY` environment variable to
   constrain the supported file formats to the subsets selected by
   `PRIMARY` or `STABLE`.  After setting this environment variable
   (e.g. `export MAGICK_CODER_STABILITY=PRIMARY`), use `gm
   convert -list format` and verify that the format support you need
   is enabled.  Selecting the `PRIMARY` or `STABLE` options blocks
   access of network-based URLs (`SSRF`_ vulnerability), but does not
   block SVG renderer access to read local image files.

PGP Public Key
--------------

The following PGP public key (belonging to Bob Friesenhahn) is used to
sign release files (there is an associated .sig file) and may be used
for private correspondence::

  -----BEGIN PGP PUBLIC KEY BLOCK-----

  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
  A0Tkhhy0LUJvYiBGcmllc2VuaGFobiA8YmZyaWVzZW5AZ3JhcGhpY3NtYWdpY2su
  b3JnPoiRBDARCAA5FiEE69/bIbAg7o/RUaiN4wEEfeEZiXUFAmsLBMIbHSBFbWFp
  bCBhZGRyZXNzIGlzIG9mZi1saW5lAAoJEOMBBH3hGYl1//UA/1BpkLT3sld26KDo
  zLm4ePwVLgjrSqYe0vmZ9BLdpYE+AP97mzrlY/uG8a97vFxNpZz5YOGfr30rxB9l
  UThmdzMenoiWBBMRCAA+FiEE69/bIbAg7o/RUaiN4wEEfeEZiXUFAlvWDuMCGwMF
  CRLMAwAFCwkIBwIGFQoJCAsCBBYCAwECHgECF4AACgkQ4wEEfeEZiXVF6QD/ZRQd
  6qSt4/Mu0jXRV+muoCCNhhEhvhR79jXyHNIdgTIA/j4sG3/LoJLmSrkbtG0zTva6
  MubgsxG74ooaZJVDPW7YtCtCb2IgRnJpZXNlbmhhaG4gPGJvYmpmcmllc2VuaGFo
  bkBnbWFpbC5jb20+iJYEExEIAD4WIQTr39shsCDuj9FRqI3jAQR94RmJdQUCW9Yi
  +wIbAwUJEswDAAULCQgHAgYVCgkICwIEFgIDAQIeAQIXgAAKCRDjAQR94RmJdZi6
  AQC/qESPGoNHalm7r/aqsbrjY4yTSUdWUWOVrcXyGkxpsgEAs12la9z6dv8dtlNZ
  Plx5uEDxn90TFhOMH2NQh01gBtTR0ojShgEQAAEBAAAAAAAAAAAAAAAA/9j/4AAQ
  SkZJRgABAQEASABIAAD/2wBDABQODxIPDRQSEBIXFRQYHjIhHhwcHj0sLiQySUBM
  S0dARkVQWnNiUFVtVkVGZIhlbXd7gYKBTmCNl4x9lnN+gXz/2wBDARUXFx4aHjsh
  ITt8U0ZTfHx8fHx8fHx8fHx8fHx8fHx8fHx8fHx8fHx8fHx8fHx8fHx8fHx8fHx8
  fHx8fHx8fHz/wAARCAEFAMQDASIAAhEBAxEB/8QAGgAAAgMBAQAAAAAAAAAAAAAA
  AAEDBAUCBv/EADUQAAEEAAUCBAQFBAMBAQAAAAEAAgMRBBIhMUEFURMiYXEjMoGR
  FEJSocEGsdHwJHLhU/H/xAAZAQADAQEBAAAAAAAAAAAAAAAAAQIDBAX/xAAgEQEB
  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
  9J0=
  =HR/T
  -----END PGP PUBLIC KEY BLOCK-----
